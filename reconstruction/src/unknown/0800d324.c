/* Upstream reuse/adaptation: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c; Parked/0800D324/0800D324.c; Git blob 207204dd4d8b8c1a7662a69d900bd1a311a3c79a.
 * Preserve the selected function ABI and its existing volatile destination
 * access contract. Packed halfword fields express the original split stores;
 * no new qualified object, explicit discarded read, or register constraint. */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 first[160];
    u16 second[160];
    u16 third[160];
    u16 fourth[160];
} ScanlinePlanes;

typedef struct __attribute__((packed)) {
    u16 first;
    u16 second;
    u16 third;
    u16 fourth;
} ScanlineRow;

/* Complete [0x0800D324, 0x0800D3BA), 150 bytes.
 * Mode 2 interleaves four planes into the inactive scanline DMA buffer. */
void Buffer55_0000D324(const u16 *state, volatile u8 *destination)
{
    const ScanlinePlanes *planes = (const ScanlinePlanes *)state;
    volatile ScanlineRow *out = (volatile ScanlineRow *)destination;
    u8 line;

    for (line = 0; line < 160; line++, out++) {
        out->first = planes->first[line];
        out->second = planes->second[line];
        out->third = planes->third[line];
        out->fourth = planes->fourth[line];
    }
}
