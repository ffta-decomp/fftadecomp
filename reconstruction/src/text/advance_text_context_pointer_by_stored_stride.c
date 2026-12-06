/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080135B8.c
 * Original SHA-256: 9fd544999a7408ba3caaae9ef73e6603a8444d12ad93b541d0e3ca0848ba590f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

/* CpuSet controls count 16-bit units; keep both distinct fill-source objects. */
enum {
    TEXT_CPUSET_FIXED_SOURCE = 0x01000000,
    TEXT_COLUMN_WORKSPACE_HALFWORDS = 0x100,
    TEXT_GLYPH_SCRATCH_HALFWORDS = 0x40,
};

struct TextContextRowAdvanceView {
    u8 *output_base;
    u8 *output_cursor;
    u16 pixel_cursor;
    u8 glyph_style;
    u8 vertical_row_offset;
    u8 row_stride_columns;
    u8 row_index;
    u8 unknown_0E[2];
    u16 column_workspace_halfwords[0x100];
    u16 glyph_scratch_halfwords[0x40];
};

extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");

/* Target: 84 bytes, 36 instructions, including both control literals. */
void AdvanceTextContextPointerByStoredStride(struct TextContextRowAdvanceView *context, u8 vertical_row_offset) __asm__("func_080135B8");

void AdvanceTextContextPointerByStoredStride(struct TextContextRowAdvanceView *context, u8 vertical_row_offset)
{
    u16 zero[2];
    u16 *fill;
    u8 row_stride_columns = context->row_stride_columns;

    context->output_cursor = context->output_base + (++context->row_index << 6) * row_stride_columns;
    context->pixel_cursor = 0;
    context->glyph_style = 0;
    context->vertical_row_offset = vertical_row_offset;
    fill = &zero[0];
    *fill = 0;
    BiosCpuSet(fill, context->column_workspace_halfwords, TEXT_CPUSET_FIXED_SOURCE | TEXT_COLUMN_WORKSPACE_HALFWORDS);
    fill = &zero[1];
    *fill = 0;
    BiosCpuSet(fill, context->glyph_scratch_halfwords, TEXT_CPUSET_FIXED_SOURCE | TEXT_GLYPH_SCRATCH_HALFWORDS);
}
