/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804ED60.c
 * Original SHA-256: 36c7a7cd96abce8163223b461a9a069a69d4bd08dcb98dd8b6d66a62cf15d6b0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[12];
    u8 *values;
} GlobalState;

extern GlobalState data_03002710;

/* 0x0804ED60..0x0804ED6C: 12 complete bytes, including the mapped-data literal. */
u8 func_0804ED60(void)
{
    return data_03002710.values[3];
}
