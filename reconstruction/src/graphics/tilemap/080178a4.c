/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080178A4.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080178A4.c
 * Git blob 316f6301ebb961bf95f732072eb5817888131463.
 * Original body unchanged; original export-name-only adaptation.
 */
/* Complete target [0x080178A4, 0x0801799C), 248 bytes, 116 instructions
 * (literal pool 0x00000FFF, 0x001FFFFF at 0x08017994):
 *
 * Copies two tile rows of a scrolling region out to the destination; the
 * record is the one 0x0801799C recolours (and 0x08085558 / 0x08017B9C read).
 * The source row is (source_row_offset + row) * 2 wrapped by rows * 2 through
 * func_08142950 (signed remainder); the destination row is row * 2.  Each row
 * is a 16-bit CpuSet (func_0814186C) of `stride` halfwords.  An optional
 * callback at +0 picks a palette for the row (called through _call_via_r3),
 * and flags & 4 gives the last two entries palette 0xD.
 */

#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

typedef u8 (*RowPalette080178A4)(void *context, u16 line);

typedef struct {
    RowPalette080178A4 row_palette;
    void *context;
    u16 *destination;
    u16 *tiles;
    u16  flags;
    u8   unknown_12[0x03];
    u8   stride;
    u8   unknown_16;
    u8   rows;
    u8   unknown_18[0x02];
    u16  source_row_offset;
    u8   unknown_1C[0x02];
    u8   destination_row_stride;
} State080178A4;

s32 CompilerSignedRemainder(s32 numerator, s32 denominator)
    __asm__("func_08142950");
void BiosCpuSet(const void *source, void *destination, u32 control)
    __asm__("func_0814186C");

void CopyTileRegionRowPair(State080178A4 *state, s8 row) __asm__("CoreGlobal36_000178A4");

void CopyTileRegionRowPair(State080178A4 *state, s8 row)
{
    u8 stride = state->stride;
    u16 first = CompilerSignedRemainder((u16)((state->source_row_offset + row) << 1), state->rows << 1);
    u16 *row_tiles = state->tiles + stride * first;
    u16 *copy = state->destination + (row << 1) * state->destination_row_stride;
    /* The ROM keeps the remainder twice: r0 scales the source row
     * (0x080178D0) and sl, set at 0x080178E4, is the callback's row counter,
     * advanced at 0x0801790E only when the callback is present. */
    u16 line = first;
    u16 i;

    for (i = 0; i < 2; i++) {
        BiosCpuSet(row_tiles, copy, ((stride * sizeof(u16)) >> 1) & 0x1FFFFF);
        if (state->row_palette) {
            u8 palette = state->row_palette(state->context, line++ >> 1);
            copy[0] = (row_tiles[0] & 0xFFF) | (palette << 12);
            copy[1] = (row_tiles[1] & 0xFFF) | (palette << 12);
        }
        if (state->flags & 4) {
            copy[stride - 2] = (row_tiles[stride - 2] & 0xFFF) | 0xD000;
            copy[stride - 1] = (row_tiles[stride - 1] & 0xFFF) | 0xD000;
        }
        row_tiles += state->stride;
        copy += state->destination_row_stride;
    }
}
