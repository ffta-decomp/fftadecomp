/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D3A30.c
 * Original SHA-256: 5cd2ae0488e59a9e1d932f56b0a0a44c9a4f5873bb03e3d2c52394743469952b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 unknown_00;
    u16 value;
} State080D3A30;

extern void *data_020159C0;
extern void *func_08005BFC(void *task);

/* Target bytes [080D3A30, 080D3A50):
 * 00 B5 05 48 00 68 32 F7 E1 F8 42 88 03 49 11 40
 * 41 80 01 BC 00 47 00 00 C0 59 01 02 DF FF 00 00.
 */
void func_080D3A30(void)
{
    State080D3A30 *state = func_08005BFC(data_020159C0);

    state->value &= ~0x20;
}
