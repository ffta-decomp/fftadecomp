/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08050DA0.c
 * Original SHA-256: 3dd0d917a68e6e2e80a47845b55de9733cde89982f1a5ca2278bc1273ab18963
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 0x08050DA0..0x08050DE8: 72 bytes, including two literal words. */
extern void func_0804D91C(u32, u32, u32, u32);

void func_08050DA0(void)
{
    g_control_flags_03000940.winin_hi = 0;
    g_control_flags_03000940.win1h_hi = 0;
    g_control_flags_03000940.win1v_hi = 0;
    g_control_flags_03000940.win1h_lo = 0;
    g_control_flags_03000940.win1v_lo = 0;
    g_control_flags_03000940.display &= 0xBFFF;
    func_0804D91C(0, 1, 0x1E, 2);
}
