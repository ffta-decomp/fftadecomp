/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801AE48.c
 * Original SHA-256: fcf6a67141ef2dff219e2e4f90cdd93a17bf3e8f72a16a548d3e20889bf7768e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0801AE48: 16 bytes including the literal pool.
 * Target: 0248808d400b012108407047407f0002.
 * Return bit 13 of the halfword at state offset 0x2C.
 */
typedef struct {
    u8 unknown_00[0x2C];
    u16 flags;
} State0801AE48;

extern State0801AE48 g_state_02007F40;

u32 func_0801AE48(void)
{
    return (g_state_02007F40.flags >> 13) & 1;
}
