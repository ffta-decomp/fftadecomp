/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DD54C.c
 * Original SHA-256: a26844737d03b0e75a52f5972206b78a32b0010db0d1c6527b33ade38d346b0c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0xC];
    u16 flags;
    u8 unknown_0e[0x16];
    s16 value;
} State080DD54C;

/* 0x080DD54C..0x080DD56C:
 * 00 B5 02 1C 91 89 08 20 08 40 04 49 00 28 01 D0
 * 24 20 11 5E 08 1C 02 BC 08 47 00 00 FF 7F 00 00. */
s32 func_080DD54C(const State080DD54C *state)
{
    return (state->flags & 8) ? state->value : 0x7FFF;
}
