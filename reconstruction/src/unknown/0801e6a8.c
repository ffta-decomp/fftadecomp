/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E6A8.c
 * Original SHA-256: 2bc140a690d7c89547c6296d77d81ee8338cf9be89916f4e1a3326b538f0e815
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* Target bytes (12):
 * 01 48 00 69 70 47 00 00 40 7f 00 02
 */
#include "abi/upstream/shubshub/ffta.h"

struct StateWordAt10 {
    u32 unknown_00[4];
    u32 value_10;
};

extern struct StateWordAt10 g_state_02007F40;

u32 func_0801E6A8(void)
{
    return g_state_02007F40.value_10;
}
