/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DD50C.c
 * Original SHA-256: d12c6c02b73282680e68b6ea64123eae303f23c1c03893c2befae57b2b86fbaf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0xC];
    u16 flags;
    u8 unknown_0e[0x12];
    s16 value;
} State080DD50C;

/* Complete target: [0x080DD50C, 0x080DD52C), 32 bytes. */
s32 func_080DD50C(const State080DD50C *state)
{
    return (state->flags & 2) ? state->value : 0x7FFF;
}
