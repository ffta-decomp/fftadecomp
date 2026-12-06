/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801AE58.c
 * Original SHA-256: 2d119be8cfbac9fd5b0e7c7c1d86dc222aa239e3ef5c53ca299edb54d302bb26
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x2c];
    u16 flags;
} State0801AE58;

extern State0801AE58 g_state_02007F40;

void func_0801AE58(u8 enabled)
{
    if (enabled)
        g_state_02007F40.flags |= 0x1000;
    else
        g_state_02007F40.flags &= 0xefff;
}
