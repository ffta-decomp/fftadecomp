#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/08080F68.c; original notices retained, no additional license grant. */

/* Complete target [0x08080F68, 0x08081078), 272 bytes, 129 instructions
 * (literal pool 0x00000FFF, 0x001FFFFF at 0x08081070):
 *
 * Recolours up to `count` entries of two rows of a tile region and copies each
 * row out.  The copy is the 16-bit CpuSet in the CpuCopy16 shape: a size in
 * bytes halved into the halfword count, as src/0808AA18.c and src/0801799C.c
 * write it.
 */

typedef struct TilemapRowPairCopyView {
    u8 unknown_00[8];
    u16 *destination;
    u16 *tiles;
    u16 flags;
    u8 unknown_12[3];
    u8 source_stride;
    u8 unknown_16;
    u8 row_pair_count;
    u8 unknown_18[2];
    u16 row_pair_index;
    u8 unknown_1C[2];
    u8 destination_stride;
    u8 palette;
} TilemapRowPairCopyView;

extern s32 ComputeTileRowSignedRemainder(s32 value, s32 divisor) __asm__("func_08142950");
extern void CopyTilemapHalfwordsBiosView(const void *source, void *destination, u32 count) __asm__("func_0814186C");

/* Recoloring is count-limited; each BIOS copy still covers the entire
 * trimmed row span. Keep the signed span arithmetic, including small widths. */
enum {
    ROW_COPY_PAIR_ROWS = 2,
    ROW_COPY_EDGE_PAIR_TILES = 2,
    ROW_COPY_TRIM_LEFT_PAIR_FLAG = 2,
    ROW_COPY_TRIM_RIGHT_PAIR_FLAG = 4,
    ROW_COPY_USE_STORED_PALETTE = 0xFF,
    TILEMAP_ENTRY_BYTES = 2,
    TILEMAP_INDEX_AND_FLIP_MASK = 0xFFF,
    TILEMAP_PALETTE_SHIFT = 12,
    BIOS_CPU_SET_HALFWORD_COUNT_MASK = 0x1FFFFF
};

void RecolorAndCopyTilemapRowPair(TilemapRowPairCopyView *state, s8 offset, u8 palette, u8 count) __asm__("func_08080F68");

void RecolorAndCopyTilemapRowPair(TilemapRowPairCopyView *state, s8 offset, u8 palette, u8 count)
{
    u16 *row_tiles;
    u16 *destination;
    u16 frame;
    s32 line;
    s32 start;
    s32 end;
    s32 size;
    /* One byte in two roles.  The ROM loads state->source_stride once (ldrb at
       0x08080F84) and keeps it in two registers: the row stride in sl
       (0x08080F86; doubled into [sp, #0x14] at 0x08080FF4 and added to
       row_tiles at 0x0808104A) and the row width in r5 (0x08080F88; the
       frame offset multiply at 0x08080FA4 and the span end at 0x08080FE4). */
    u32 stride = state->source_stride;
    u8 width = stride;
    s32 row;
    s32 column;
    s32 colored;

    frame = state->row_pair_index + offset;
    frame *= ROW_COPY_PAIR_ROWS;
    frame = ComputeTileRowSignedRemainder(frame, state->row_pair_count * ROW_COPY_PAIR_ROWS);
    row_tiles = state->tiles + frame * width;
    line = offset * ROW_COPY_PAIR_ROWS;
    destination = state->destination + line * state->destination_stride;
    if (palette == ROW_COPY_USE_STORED_PALETTE)
        palette = state->palette;
    start = (state->flags & ROW_COPY_TRIM_LEFT_PAIR_FLAG) ? ROW_COPY_EDGE_PAIR_TILES : 0;
    if (state->flags & ROW_COPY_TRIM_RIGHT_PAIR_FLAG)
        end = width - ROW_COPY_EDGE_PAIR_TILES;
    else
        end = width;
    size = (end - start) * TILEMAP_ENTRY_BYTES;
    for (row = 0; row < ROW_COPY_PAIR_ROWS; row++) {
        colored = 0;
        for (column = start; column < end; column++) {
            if (colored++ < count)
                row_tiles[column] = (row_tiles[column] & TILEMAP_INDEX_AND_FLIP_MASK) | (palette << TILEMAP_PALETTE_SHIFT);
        }
        CopyTilemapHalfwordsBiosView(row_tiles + start, destination + start, (size / TILEMAP_ENTRY_BYTES) & BIOS_CPU_SET_HALFWORD_COUNT_MASK);
        row_tiles += stride;
        destination += state->destination_stride;
    }
}
