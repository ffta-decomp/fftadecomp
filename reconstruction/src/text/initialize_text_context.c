/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013528.c
 * Original SHA-256: 4cef428267aa7077a5a5f68764b19d6c889fffc00f88824773805d7067596dd1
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

typedef struct {
    const void *output_base;
    const void *output_cursor;
    u16 pixel_cursor;
    u8 glyph_style;
    u8 vertical_row_offset;
    u8 row_stride_columns;
    u8 row_index;
    u8 unknown_0E[2];
    u16 column_workspace_halfwords[0x100];
    u16 glyph_scratch_halfwords[0x40];
} TextContextResetView;

extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");

/* Complete target: [0x08013528, 0x08013570), 72 bytes. */
void InitializeTextContext(TextContextResetView *context, const void *output_base) __asm__("func_08013528");

void InitializeTextContext(TextContextResetView *context, const void *output_base)
{
    u16 first_zero;
    u16 second_zero;

    context->output_base = output_base;
    context->output_cursor = output_base;
    context->pixel_cursor = 0;
    context->glyph_style = 0;
    context->vertical_row_offset = 0;
    context->row_stride_columns = 0;
    context->row_index = 0;
    first_zero = 0;
    BiosCpuSet(&first_zero, context->column_workspace_halfwords, TEXT_CPUSET_FIXED_SOURCE | TEXT_COLUMN_WORKSPACE_HALFWORDS);
    second_zero = 0;
    BiosCpuSet(&second_zero, context->glyph_scratch_halfwords, TEXT_CPUSET_FIXED_SOURCE | TEXT_GLYPH_SCRATCH_HALFWORDS);
}
