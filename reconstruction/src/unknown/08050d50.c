/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08050D50.c
 * Original SHA-256: 1b246094e7d6b8b7e4d6c20947d67be4135a85dc84a14a1815fb787227a2820f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 08050D50..08050DA0: 80 bytes. */
extern void func_0804D91C(u32, u32, u32, u32);

void func_08050D50(void)
{
    g_control_flags_03000940.winin_hi = 0x13;
    g_control_flags_03000940.win1h_hi = 0;
    g_control_flags_03000940.win1v_hi = 8;
    g_control_flags_03000940.win1h_lo = 0xF0;
    g_control_flags_03000940.win1v_lo = 0x18;
    g_control_flags_03000940.display |= 0x4000;
    func_0804D91C(2, 2, 26, 6);
}
