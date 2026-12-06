/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08121E3C.c
 * Original SHA-256: b5393d14abca266bfc1017be59c930c82396d8522cf06a3580d83fde55c89be8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x0E];
    u8 field_0E;
} State08121E3C;

extern State08121E3C *data_020159CC;

/* Complete [0x08121E3C, 0x08121E48), 12 bytes.
 * 01 48 00 68 80 7B 70 47 CC 59 01 02
 */
u8 func_08121E3C(void)
{
    return data_020159CC->field_0E;
}
