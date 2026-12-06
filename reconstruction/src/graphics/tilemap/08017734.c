/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08017734.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08017734.c
 * Git blob e7cbf75793d114c1bd4b6e4b5644ca9c9bf1d183.
 * Original body unchanged; original export-name-only adaptation.
 */
/* Complete target [0x08017734, 0x0801784C), 280 bytes, 128 instructions
 * (literal pools 0x00000FFF, 0x001FFFFF at 0x080177D0 and 0x001FFFFF at
 * 0x08017848):
 *
 * Copies ReadTileRegionVisibleRows(region) * 2 tile rows of a region record (the layout
 * of src/08017618.c and src/0801799C.c) out to its destination.  Each source
 * row is `row + n` wrapped by rows * 2 through func_08142950 (signed
 * remainder).  With a palette callback the first two tiles of the row get
 * the callback's palette for item index / 2 and the rest is copied from the
 * third tile on; without one the whole row is copied.  `flags & 4` gives the
 * last two tiles palette 0xD.
 */

#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

typedef struct {
    u8 (*row_palette)(void *context, u16 line);
    void *context;
    u16 *destination;
    u16 *tiles;
    u16 flags;
    u8 width;
    u8 unknown_13[2];
    u8 stride;
    u8 unknown_16;
    u8 rows;
    u8 unknown_18[6];
    u8 destination_row_stride;
} TileRegion;

/* The int return of an implicit declaration: this call precedes the u16
 * definition (src/08017B50.c) in its module, and with u16 here r5 and r6
 * swap (22 halfwords, every declaration order).  0x08017E28, the module's
 * other caller, follows the definition and needs u16; src/0804F948.c needs
 * the int view too. */
s32 ReadTileRegionVisibleRows(TileRegion *region)
    __asm__("func_08017B50");
s32 CompilerSignedRemainder(s32 numerator, s32 denominator)
    __asm__("func_08142950");
void BiosCpuSet(const void *source, void *destination, u32 control)
    __asm__("func_0814186C");

void CopyTileRegionVisibleRows(TileRegion *region, u16 row) __asm__("CoreDependency29_00017734");

void CopyTileRegionVisibleRows(TileRegion *region, u16 row)
{
    u16 *source;
    u32 stride;
    s32 width;
    u16 index = row;
    u16 count = ReadTileRegionVisibleRows(region) * 2;
    s32 i;
    u16 *destination;

    stride = region->stride;
    width = region->width;
    destination = region->destination;
    for (i = count; i != 0; i--, row++) {
        row = CompilerSignedRemainder(row, region->rows * 2);
        source = region->tiles + row * stride;
        if (region->row_palette) {
            u8 palette = region->row_palette(region->context, index++ >> 1);
            s32 size;

            destination[0] = (source[0] & 0xFFF) | (palette << 12);
            destination[1] = (source[1] & 0xFFF) | (palette << 12);
            /* The byte size of the copy: the ROM forms (width - 2) << 1
             * before the loop (0x0801776A-0x08017770) and halves it with
             * asrs #1 at the call (0x080177C4), as src/0801799C.c halves
             * its byte size for the same CpuSet call. */
            size = (width - 2) * 2;
            BiosCpuSet(source + 2, destination + 2, (size / 2) & 0x1FFFFF);
        } else {
            /* The same byte size for the whole row; the halving folds here,
             * as in src/0801799C.c, and the ROM loads width into r2 ahead of
             * the source and destination moves (0x080177D8). */
            s32 size = width * 2;

            BiosCpuSet(source, destination, (size / 2) & 0x1FFFFF);
        }
        if (region->flags & 4) {
            destination[stride - 2] = (source[stride - 2] & 0xFFF) | 0xD000;
            destination[stride - 1] = (source[stride - 1] & 0xFFF) | 0xD000;
        }
        destination += region->destination_row_stride;
    }
}
