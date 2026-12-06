/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080096E0.c
 * Original SHA-256: cff38cb278470dc00b82a2931a20fc40e8b00a0ab63382730db3e77abcd0bad4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* Complete [0x080096E0, 0x08009728): 72 bytes, including the literal pool. */
void func_080096E0(void)
{
    g_control_flags_03000940.winout_lo = 63;
    g_control_flags_03000940.winin_lo = 31;
    g_control_flags_03000940.win0h_hi = 16;
    g_control_flags_03000940.win0v_hi = 16;
    g_control_flags_03000940.win0h_lo = 224;
    g_control_flags_03000940.win0v_lo = 64;
    g_control_flags_03000940.display |= 0x2000;
}
