/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801AE34.c
 * Original SHA-256: c4288e39f26177185a96e9d6eaaa95226eb44e4e493b640e1c0388b5f604302e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: 034a918d8023db01181c084390857047407f0002 (20 bytes). */
typedef struct {
    u8 unknown_00[0x2C];
    u16 flags;
} State0801AE34;

extern State0801AE34 g_state_02007F40;

void func_0801AE34(void)
{
    g_state_02007F40.flags |= 0x4000;
}
