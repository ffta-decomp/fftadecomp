/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CBB40.c
 * Original SHA-256: 7118f9e73b461fc55ca827abcf8734586ad71a60766197e5f67b8057b0c0bae5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_0000[0x2FC2];
    u8 mode : 2;
    u8 unknown_02 : 6;
} Selection080CBB40;

extern Selection080CBB40 g_state_02000000;
extern const u8 data_0841A760[];
extern const u8 data_0841BD40[];
extern const u8 data_0841B260[];

const u8 *func_080CBB40(void)
{
    switch (g_state_02000000.mode) {
    case 2:
        return data_0841A760;
    case 1:
        return data_0841BD40;
    default:
        return data_0841B260;
    }
}
