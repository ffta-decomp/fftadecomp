/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08137A80.c
 * Original SHA-256: 1755a3478e6e9732c8288bffc6aeaf289f850b535b7c7765b1a41232845067fe
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete [0x08137A80, 0x08137A9C): 28 bytes, 10 reachable Thumb instructions.
 * 021c1168034848430349401810604000400c70476d4ec64139300000
 */
u16 func_08137A80(void *state)
{
    u32 *value = state;

    *value = *value * 0x41C64E6D + 0x3039;
    return (*value >> 16) & 0x7FFF;
}
