/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804E9C4.c
 * Original SHA-256: e658c29a8ed25aba2a98b13d3db1fff95aba673da51149554b1f0ff026c53c81
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x10];
    u32 value;
} State0804E9C4;

extern State0804E9C4 *data_0201F548;

/* 0x0804E9C4..0x0804E9D0: 12 bytes, including the global-pointer literal. */
void func_0804E9C4(u32 value)
{
    data_0201F548->value = value;
}
