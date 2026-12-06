/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D2F0C.c
 * Original SHA-256: 17570c17ed59dfb5cf30d929a86967245b598ac32ec4f6af7e5e8ce278129e8c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_000[0x102];
    u8 field_102;
    u8 field_103;
} State080D2F0C;

/* 0x080D2F0C..0x080D2F2C:
 * 06 4A 81 18 01 3A 80 18 00 78 40 00 09 78 40 18
 * 40 10 01 30 00 04 00 0C 70 47 00 00 03 01 00 00. */
u16 func_080D2F0C(const State080D2F0C *state)
{
    return (state->field_103 + state->field_102 * 2) / 2 + 1;
}
