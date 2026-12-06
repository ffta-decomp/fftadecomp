/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013800.c
 * Original SHA-256: 29466dc36a219942bdc464bd271623ed8619a08eb313be83bfdb7a5af4e69b15
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

enum { TEXT_COLUMN_ROW_COUNT = 16, TEXT_ROW_COLUMN_COUNT = 8 };

typedef struct TextColumnState {
    u8 unknown_00[0x10];
    u32 columns[TEXT_COLUMN_ROW_COUNT][TEXT_ROW_COLUMN_COUNT];
} TextColumnState;

/* 08013800..08013856: 86 bytes, 43 instructions. */
void ClearTextContextColumn(TextColumnState *state, u32 column) __asm__("func_08013800");

void ClearTextContextColumn(TextColumnState *state, u32 column)
{
    u32 *cell = &state->columns[0][column];

    cell[0] = 0;
    cell[8] = 0;
    cell[16] = 0;
    cell[24] = 0;
    cell[32] = 0;
    cell[40] = 0;
    cell[48] = 0;
    cell[56] = 0;
    cell[64] = 0;
    cell[72] = 0;
    cell[80] = 0;
    cell[88] = 0;
    cell[96] = 0;
    cell[104] = 0;
    cell[112] = 0;
    cell[120] = 0;
}
