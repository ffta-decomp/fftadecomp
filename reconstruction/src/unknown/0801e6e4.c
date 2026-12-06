/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E6E4.c
 * Original SHA-256: 6f99eddb45450202286b9dcccc4aba53d147daf7ff4f2e171387386461508182
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* Target bytes (12):
 * 01 48 c0 8b 70 47 00 00 40 7f 00 02
 */
#include "abi/upstream/shubshub/ffta.h"

struct StateHalfwordAt1E {
    u16 unknown_00[15];
    u16 value_1E;
};

extern struct StateHalfwordAt1E g_state_02007F40;

u16 func_0801E6E4(void)
{
    return g_state_02007F40.value_1E;
}
