/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0809AC88.c
 * Original SHA-256: 8a756de1594212397577e4f9784cf03d88fb8476aba684b8f80bf4d888da269f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0809AC88..0x0809ACA2: 26 bytes. */
typedef struct {
    u8 unknown_00[0x74];
    s8 enabled;
} FlagState;

u32 func_0809AC88(FlagState *state, u32 *result)
{
    if (state->enabled == 0)
        return 1;
    *result = 1;
    return 1;
}
