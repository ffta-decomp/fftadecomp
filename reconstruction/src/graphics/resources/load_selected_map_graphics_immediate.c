#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801A15C.c; SHA256 d021bfda546c7fc20c043f5c51ea3d17fe2f6c9c6c6f3a6096a103370b845e9b; original notices retained. */

/* Complete [0x0801A15C, 0x0801A320): 452 bytes, 189 instructions.
 * f0b586b003a804a905aa04f091fa04f0bbfa0749
 * 0888ff280ed1002000900399044a684627f172fb
 * 00f0ccf8bee00000107f0002f8130001114b0988
 * 58200a1c4243d218117850780002084391780904
 * 0143d07800060843c418251d6178a07800020843
 * e17809040143021c2078122808d103998918281c
 * 27f15afb23e0000004915608022810d12c1d0398
 * 83186978a87800020843e978090401434a02d20a
 * 201c191c27f132fb0de0102804d10399201c27f1
 * 3dfb06e0039b4a02d20a281c191c27f123fb0020
 * 019001a80399144a27f11cfb134d2f8802ac6946
 * 0931201c04f04afa2078400146190f4b0f480188
 * 58200a1c4243d218117b507b00020843917b0904
 * 0143d07b00060843c418251d207810280cd1201c
 * 311c27f10bfb14e0080000016038000304915608
 * 107f0002204b6178a07800020843e27812040243
 * 1b68301c291c27f1d5ff1b4807801b4a1b480188
 * 582048438318197d587d00020843997d09040143
 * d87d0006084300281cd08418197e587e00020843
 * 997e09040143d87e0006084380181a7f597f0902
 * 11439a7f12040a43d97f09061143237862781202
 * 1a43920827f1b0fa06b0f0bc01bc0047bcd43608
 * 6038000304915608107f0002
 */

enum {
    MAP_SELECTION_NONE = 0xFF,
    MAP_RESOURCE_OFFSET_LZ77 = 0x12,
    MAP_RESOURCE_OFFSET_RAW = 2,
    MAP_RESOURCE_LZ77 = 0x10,
    MAP_TILE_BYTES = 32,
    MAP_PALETTE_BANK_BYTES = 32,
    MAP_EMPTY_TILE_FILL_BYTES = 0x4FE0,
};

typedef struct __attribute__((packed)) {
    u32 tiles_offset;
    u32 unknown_04;
    u32 unknown_08;
    u32 palette_offset;
    u32 unknown_10;
    u32 animation_offset;
    u32 animation_source;
    u32 animation_destination_address;
    u32 first[4];
    u32 second[4];
    u32 parameters[4];
    u8 unknown_50[8];
} MapRecord;

typedef struct __attribute__((packed)) {
    u8 type;
    u32 byte_count_or_offset : 24;
} PackedMapResourceHeader;

typedef struct __attribute__((packed)) {
    u16 byte_count;
} MapAnimationHeader;

typedef struct {
    u16 index;
} MapSelection;

extern MapSelection CurrentMapSelection __asm__("data_02007F10");
extern u16 MapPaletteShadow[] __asm__("data_03003860");
extern const MapRecord MapResourceRecords[] __asm__("data_08569104");
extern void (*const ResourceCopyBytesCallback)(void *destination, const void *source, u32 length)
    __asm__("data_0836D4BC");

extern void ReadCurrentMapTransferAddresses(u32 *first, u32 *second, u32 *third) __asm__("func_0801E68C");
extern u16 ReadCurrentMapFillTile(void) __asm__("func_0801E6E4");
extern void ReadCurrentMapPaletteSpan(u8 *first, u8 *second) __asm__("func_0801E6D4");
extern void LoadSelectedMapPalette(void) __asm__("func_0801A320");
extern void BiosCpuFastSet(const void *source, void *destination, u32 control) __asm__("func_08141868");
extern void BiosLz77UnCompVram(const void *source, void *destination) __asm__("func_0814188C");
extern void BiosLz77UnCompWram(const void *source, void *destination) __asm__("func_08141890");

/* The SDK's CpuFastFill (pret include/gba/macro.h): func_08141868 is
 * CpuFastSet and 0x01000000 is CPU_FAST_SET_SRC_FIXED.  Each fill stores its
 * zero to its own word and passes that word's address (str r0, [sp] and
 * mov r0, sp at 0x0801A178; str r0, [sp, #4] and add r0, sp, #4 at
 * 0x0801A224).  Both words sit below the u8 pair at sp+8 and the three
 * output words at sp+0xC: agbcc gives a volatile temporary its slot as it
 * expands the declaration, while a plain u32 whose address is taken gets
 * one only after every other object. */
#define CpuFastFill(value, dest, size)                                    \
{                                                                         \
    volatile u32 tmp = (volatile u32)(value);                             \
    BiosCpuFastSet((void *)&tmp, (dest),                                   \
        0x01000000 | ((size) / (32 / 8) & 0x1FFFFF));                     \
}

/* The SDK's CpuFastCopy (pret include/gba/macro.h): its count is the byte
 * size divided by 4 as a signed int, then masked. */
#define CpuFastCopy(src, dest, size)                                      \
    BiosCpuFastSet((src), (dest), ((size) / (32 / 8) & 0x1FFFFF))

/* The map loader in one call: func_0801A518 does this work one step per
 * call.  No BL and no word in the ROM reach this function, and it decodes
 * tile types 0x12, 2 and 0x10 only: every record of data_08569104 has type
 * 0x20 or 0x22, which func_0801A518 unpacks with func_0800543C.  The tile
 * and palette resources share one header and one payload pointer (r4 and
 * r5 in both, 0x0801A1B4 and 0x0801A268). */
void LoadSelectedMapGraphicsImmediate(void) __asm__("func_0801A15C");

void LoadSelectedMapGraphicsImmediate(void)
{
    u32 tile_target;
    u32 second;
    u32 third;
    const PackedMapResourceHeader *header;
    const PackedMapResourceHeader *payload;
    s32 tile_byte_count;
    u16 tile_destination_byte_offset;
    u8 type;

    ReadCurrentMapTransferAddresses(&tile_target, &second, &third);
    /* Its result, the map's fill tile, is dropped (bl at 0x0801A16A):
     * func_0801A518 clears that tile's 32 bytes, first + (tile & 0x3FF) * 32,
     * where the second fill below clears the 32 bytes at first. */
    ReadCurrentMapFillTile();
    if (CurrentMapSelection.index == MAP_SELECTION_NONE) {
        /* The 0x13F8 words func_0801A518 clears with func_08000B68. */
        CpuFastFill(0, (void *)tile_target, MAP_EMPTY_TILE_FILL_BYTES);
        LoadSelectedMapPalette();
    } else {
        header = (const PackedMapResourceHeader *)
            ((const u8 *)MapResourceRecords
             + MapResourceRecords[CurrentMapSelection.index].tiles_offset);
        payload = header + 1;
        tile_byte_count = header->byte_count_or_offset;
        tile_destination_byte_offset = header->byte_count_or_offset;
        type = header->type;
        if (type == MAP_RESOURCE_OFFSET_LZ77)
            BiosLz77UnCompVram(payload, (void *)(tile_target + tile_destination_byte_offset));
        else if (type == MAP_RESOURCE_OFFSET_RAW)
            CpuFastCopy(payload + 1, (void *)(tile_target + tile_destination_byte_offset), payload->byte_count_or_offset);
        else if (type == MAP_RESOURCE_LZ77)
            BiosLz77UnCompVram(header, (void *)tile_target);
        else
            CpuFastCopy(payload, (void *)tile_target, tile_byte_count);
        CpuFastFill(0, (void *)tile_target, MAP_TILE_BYTES);

        {
            u16 saved = MapPaletteShadow[0];
            u8 first_palette_bank;
            u8 palette_bank_count;
            u8 *destination;

            ReadCurrentMapPaletteSpan(&first_palette_bank, &palette_bank_count);
            destination = (u8 *)MapPaletteShadow + first_palette_bank * MAP_PALETTE_BANK_BYTES;
            header = (const PackedMapResourceHeader *)
                ((const u8 *)MapResourceRecords
                 + MapResourceRecords[CurrentMapSelection.index].palette_offset);
            payload = header + 1;
            if (header->type == MAP_RESOURCE_LZ77)
                BiosLz77UnCompWram(header, destination);
            else
                ResourceCopyBytesCallback(destination, payload, header->byte_count_or_offset);
            MapPaletteShadow[0] = saved;
        }

        if (MapResourceRecords[CurrentMapSelection.index].animation_offset != 0) {
            const u8 *base = (const u8 *)MapResourceRecords;
            const MapRecord *record = &MapResourceRecords[CurrentMapSelection.index];
            const MapAnimationHeader *animation =
                (const MapAnimationHeader *)(base + record->animation_offset);
            const u8 *source = base + record->animation_source;
            void *destination = (void *)record->animation_destination_address;

            CpuFastCopy(source, destination, animation->byte_count);
        }
    }
}
