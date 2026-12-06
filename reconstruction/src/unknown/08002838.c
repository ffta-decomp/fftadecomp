/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08002838.c
 * Original SHA-256: c39cff9e2c2526ff0e1455ba19ed1ab02c9fdea57b9202fd503144af57396bd9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// 0x08002838-0x080028C8: 144 bytes, including the trailing literal pool.
// Four steps of the linear congruential generator, each reduced modulo
// range + 1, combined as (a + b - c - d) / 2.

extern u32 g_state_030034B0;

static inline u32 Random(void)
{
    g_state_030034B0 = g_state_030034B0 * 0x41C64E6D + 0x3039;
    return (g_state_030034B0 >> 16) & 0x7FFF;
}

s16 func_08002838(s32 range)
{
    s32 a = Random();
    s32 b = Random();
    s32 c = Random();
    s32 d = Random();

    range++;
    return (a % range + b % range - c % range - d % range) / 2;
}
