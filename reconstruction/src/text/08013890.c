/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013890.c
 * Original SHA-256: eed3edd9a372264df8df25da7f1a6a6baa49e20bbb4ed53ce164c6a0c1b7af51
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

enum { TEXT_COLUMN_ROW_COUNT = 16, TEXT_ROW_COLUMN_COUNT = 8 };

typedef struct TextColumnBufferView {
    u32 unknown_00;
    u32 *output_columns;
    u8 unknown_08[8];
    u32 rows[TEXT_COLUMN_ROW_COUNT][TEXT_ROW_COLUMN_COUNT];
} TextColumnBufferView;

/* 08013890..08013910: 128 bytes, 64 instructions. */
void CopyTextContextColumnToBuffer(TextColumnBufferView *matrix, u32 source_index, u32 destination_index)
    __asm__("func_08013890");

void CopyTextContextColumnToBuffer(TextColumnBufferView *matrix, u32 source_index, u32 destination_index)
{
    u32 *source = &matrix->rows[0][source_index];
    u32 *destination = matrix->output_columns + destination_index * TEXT_COLUMN_ROW_COUNT;

    destination[0] = source[0];
    destination[1] = source[8];
    destination[2] = source[16];
    destination[3] = source[24];
    destination[4] = source[32];
    destination[5] = source[40];
    destination[6] = source[48];
    destination[7] = source[56];
    destination[8] = source[64];
    destination[9] = source[72];
    destination[10] = source[80];
    destination[11] = source[88];
    destination[12] = source[96];
    destination[13] = source[104];
    destination[14] = source[112];
    destination[15] = source[120];
}
