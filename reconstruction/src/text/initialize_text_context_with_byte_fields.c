/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013570.c
 * Original SHA-256: 38324e37f5ccff392dfc62891c3ac052e90fd4679990bc09e2fe3bbea97cc3a8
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
    void *output_base;
    void *output_cursor;
    u16 pixel_cursor;
    u8 glyph_style;
    u8 vertical_row_offset;
    u8 row_stride_columns;
    u8 row_index;
    u8 unknown_0E[2];
    u8 column_workspace_bytes[0x200];
    u8 glyph_scratch_bytes[0];
} TextContextByteFieldView;

extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");

/* Complete target [0x08013570, 0x080135B8): 72 bytes, 30 instructions. */
void InitializeTextContextWithByteFields(TextContextByteFieldView *state, void *output_base, u8 row_stride_columns, u8 vertical_row_offset) __asm__("func_08013570");

void InitializeTextContextWithByteFields(TextContextByteFieldView *state, void *output_base, u8 row_stride_columns, u8 vertical_row_offset)
{
    u16 first;
    u16 second;

    state->output_base = output_base;
    state->output_cursor = output_base;
    state->pixel_cursor = 0;
    state->glyph_style = 0;
    state->vertical_row_offset = vertical_row_offset;
    state->row_stride_columns = row_stride_columns;
    state->row_index = 0;
    first = 0;
    BiosCpuSet(&first, state->column_workspace_bytes, TEXT_CPUSET_FIXED_SOURCE | TEXT_COLUMN_WORKSPACE_HALFWORDS);
    second = 0;
    BiosCpuSet(&second, state->glyph_scratch_bytes, TEXT_CPUSET_FIXED_SOURCE | TEXT_GLYPH_SCRATCH_HALFWORDS);
}
