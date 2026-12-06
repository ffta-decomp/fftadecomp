#include "graphics/map_arrangement_stream.h"

struct MapArrangementLoadStateView {
    u8 previous_fields[360];
    u32 pending_transfer;
    u32 unknown364;
    u32 transfer_relocation_base;
    u8 unknown372[12];
    u8 transfer_flags;
};

extern struct MapArrangementLoadStateView MapArrangementLoadState __asm__("MapRenderState");
extern const u8 MapResourceRecords[];
extern u8 MapArrangementPatchScratch[] __asm__("MapPatchScratch");
extern void *SelectMapArrangementBufferVoidView(u32 bank) __asm__("SelectMapBank");
extern u32 ReadMapFillTileWideResult(void) __asm__("ReadMapBankFill");
extern void BiosCpuFastSet(const void *source, void *destination, u32 control) __asm__("CopyMapBank");
extern void BiosLz77UnCompWram(const void *source, void *destination) __asm__("DecompressMapBank");
extern void ConfigureMapArrangementStreamByteView(const u8 *source) __asm__("ApplyMapBankPatches");
extern u32 ProcessMapArrangementRunsWordView(u32 handle, u32 input, u32 index,
                                u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) __asm__("QueueMapBankTransfer");

/* The integer carriers below retain this caller ABI. Configure writes the
 * pending input, relocation base and flags; Process applies runs immediately.
 * Keep the recursive reference load and every macro read in original order. */
enum {
    MAP_ARRANGEMENT_RAW_PATCHES = 1,
    MAP_ARRANGEMENT_LZ77 = 16,
    MAP_ARRANGEMENT_LZ77_PATCHES = 17,
    MAP_ARRANGEMENT_REFERENCE_NONE = 0x00FFFFFF,
    MAP_RESOURCE_RECORD_BYTES = 88,
    MAP_ARRANGEMENT_FILL_CONTROL = 0x01001000,
    MAP_ARRANGEMENT_COPY_WORD_COUNT = 0x1000,
    MAP_ARRANGEMENT_RUN_BUDGET = 0x800
};


#define READ_MAP_ARRANGEMENT_REFERENCE() do {                                  \
    u32 byte_part  = stream[1];            \
    u32 combined  = stream[2];             \
    ;       \
    combined = (combined << 8) | byte_part;                     \
    ;                       \
    byte_part = (u32)stream[3] << 16;                           \
    map_index = byte_part | combined;                          \
    ;                     \
} while (0)

#define LOAD_REFERENCED_MAP_ARRANGEMENT() do {                                      \
    u32 record_address ;                            \
    const u8 *record_table ;                   \
    u32 record_stride  = MAP_RESOURCE_RECORD_BYTES;                     \
    u32 packed_low ;                           \
    u32 packed_high ;                          \
    const u8 *record;                                       \
    ;                       \
    record_address = map_index;                                      \
    ;                    \
    record_address *= record_stride;                                           \
    ;                    \
    record_table = MapResourceRecords;                              \
    ;                      \
    record_address += (u32)record_table;                             \
    ;                    \
    record = (const u8 *)record_address;                   \
    packed_low = record[4];                                         \
    packed_high = record[5];                                        \
    ;    \
    packed_high = (packed_high << 8) | packed_low;                  \
    ;                       \
    packed_low = ((u32)record[6] << 16) | packed_high;              \
    ;                        \
    packed_high = ((u32)record[7] << 24) | packed_low;               \
    ;                       \
    packed_high += (u32)record_table;                               \
    ;                       \
    LoadMapArrangementStream((const u8 *)packed_high);                  \
} while (0)

#define FILL_MAP_ARRANGEMENT_BUFFER() do {                       \
    u32 pattern = (u16)ReadMapFillTileWideResult();             \
    fill_word = pattern | (pattern << 16);           \
    BiosCpuFastSet(&fill_word, bank, MAP_ARRANGEMENT_FILL_CONTROL);         \
} while (0)

void LoadMapArrangementStream(const u8 *stream)
{
    void *bank ;
    u32 tag ;
    u32 map_index ;
    u32 fill_word;
    const u8 *patch;
    u32 pending_transfer;
    u32 transfer_relocation_base;
    u8 transfer_flags;

    bank = SelectMapArrangementBufferVoidView(0);

    tag = stream[0];

    if (tag == MAP_ARRANGEMENT_LZ77) {
        BiosLz77UnCompWram((const u8 *)stream, bank);
        return;
    }
    if (tag != MAP_ARRANGEMENT_RAW_PATCHES)
        goto check_compressed;

    READ_MAP_ARRANGEMENT_REFERENCE();
    if (map_index == MAP_ARRANGEMENT_REFERENCE_NONE)
        goto seed_raw_patches;
    LOAD_REFERENCED_MAP_ARRANGEMENT();
    goto raw_patches;
seed_raw_patches:
    FILL_MAP_ARRANGEMENT_BUFFER();
raw_patches:
    patch = (const u8 *)stream + 4;
    goto transfer;

check_compressed:
    if (tag != MAP_ARRANGEMENT_LZ77_PATCHES)
        goto raw_bank;
    READ_MAP_ARRANGEMENT_REFERENCE();
    if (map_index == MAP_ARRANGEMENT_REFERENCE_NONE)
        goto seed_compressed_patches;
    LOAD_REFERENCED_MAP_ARRANGEMENT();
    goto compressed_patches;
seed_compressed_patches:
    FILL_MAP_ARRANGEMENT_BUFFER();
compressed_patches:
    BiosLz77UnCompWram((const u8 *)stream + 4, MapArrangementPatchScratch);
    patch = MapArrangementPatchScratch;

transfer:
    ConfigureMapArrangementStreamByteView(patch);
    pending_transfer = MapArrangementLoadState.pending_transfer;
    transfer_relocation_base = MapArrangementLoadState.transfer_relocation_base;
    transfer_flags = MapArrangementLoadState.transfer_flags;
    MapArrangementLoadState.pending_transfer = ProcessMapArrangementRunsWordView(pending_transfer, transfer_relocation_base,
                                                         transfer_flags, 0, 0, 0, 0, MAP_ARRANGEMENT_RUN_BUDGET);
    return;

raw_bank:
    BiosCpuFastSet((const u8 *)stream + 4, bank, MAP_ARRANGEMENT_COPY_WORD_COUNT);
}
