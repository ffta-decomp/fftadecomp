/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801360C.c
 * Original SHA-256: b6717c30ba6e8eab3bc379453e4256982aceb552ad02fcdb3501e5f0f0469735
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

typedef struct {
    u32 unknown_00;
    u8 *output_cursor;
    u16 pixel_cursor;
    u8 glyph_style;
    u8 unknown_0B[0x205];
    u8 glyph_scratch[1];
} TextGlyphLayoutView;

s16 ApplyTextGlyphStyleAndGetWidth(void *glyph_scratch, s16 requested_glyph_index, u8 glyph_style) __asm__("func_0801348C");
void OrShiftedGlyphBitmapIntoColumns(u8 *context, s32 word_column, s32 source_block, s32 pixel_shift) __asm__("func_080139B8");
void CopyTextContextColumnToBuffer(TextGlyphLayoutView *context, u32 source_column, u32 destination_column) __asm__("func_08013890");
void CopyTextContextColumn(TextGlyphLayoutView *context, u32 destination_column, u32 source_column) __asm__("func_08013910");
void ClearTextContextColumns(TextGlyphLayoutView *context, s32 first_column, s32 column_count) __asm__("func_08013858");

/* Complete target: [0x0801360C, 0x08013728), 284 bytes. */
void LayoutTextContextGlyphRows(TextGlyphLayoutView *context, s32 requested_glyph_index) __asm__("func_0801360C");

void LayoutTextContextGlyphRows(TextGlyphLayoutView *context, s32 requested_glyph_index)
{
    s32 pixel_shift = context->pixel_cursor & 7;
    s32 glyph_width = ApplyTextGlyphStyleAndGetWidth(context->glyph_scratch, requested_glyph_index, context->glyph_style);
    s32 remaining_pixels = glyph_width;
    s32 column_index = 0;
    s32 occupied_pixels;

    if (pixel_shift == 0) {
        occupied_pixels = glyph_width;
        if (remaining_pixels > 0) {
            do {
                OrShiftedGlyphBitmapIntoColumns((u8 *)context, column_index, column_index, 0);
                CopyTextContextColumnToBuffer(context, column_index, column_index);
                remaining_pixels -= 8;
                if (remaining_pixels < 0) {
                    break;
                }
                column_index++;
            } while (remaining_pixels > 0);
        }
    } else {
        OrShiftedGlyphBitmapIntoColumns((u8 *)context, 0, 0, pixel_shift);
        CopyTextContextColumnToBuffer(context, 0, 0);
        {
            s32 after_first_column = glyph_width - 8;
            remaining_pixels = after_first_column + pixel_shift;
        }
        occupied_pixels = pixel_shift + glyph_width;
        if (remaining_pixels > 0) {
            column_index = 1;
            do {
                if (column_index <= 1) {
                    OrShiftedGlyphBitmapIntoColumns((u8 *)context, column_index, column_index, pixel_shift);
                }
                CopyTextContextColumnToBuffer(context, column_index, column_index);
                remaining_pixels -= 8;
                if (remaining_pixels < 0) {
                    break;
                }
                column_index++;
            } while (remaining_pixels > 0);
        }
    }

    pixel_shift = occupied_pixels;
    context->pixel_cursor += glyph_width;
    context->output_cursor += (pixel_shift & 0xFFF8) * 8;
    if (column_index) {
        CopyTextContextColumn(context, 6, column_index - 1);
    } else {
        CopyTextContextColumn(context, 6, 0);
    }
    if ((pixel_shift & 7) == 0) {
        ClearTextContextColumns(context, 0, 0);
    } else {
        CopyTextContextColumn(context, 7, column_index);
        if (column_index) {
            CopyTextContextColumn(context, 0, column_index);
            ClearTextContextColumns(context, 1, column_index);
        }
    }
}
