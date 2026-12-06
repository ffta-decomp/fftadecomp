/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802A370.c
 * Original SHA-256: 2bedc23344a52e0ef0e85d44f4bd669cec7967f396c46fd284f0c35a1df3ea35
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* Complete body 0x0802A370..0x0802A424: 180 bytes including literal pools. */
void func_0802A370(u8 x, u8 y, u8 width, u8 height)
{
    if (x == 0 && y == 0 && width == 0 && height == 0) {
        g_control_flags_03000940.display &= 0xBFFF;
        g_control_flags_03000940.win1h_hi = 0;
        g_control_flags_03000940.win1v_hi = 0;
        g_control_flags_03000940.win1h_lo = 0;
        g_control_flags_03000940.win1v_lo = 0;
        g_control_flags_03000940.winin_hi = 0;
    } else {
        g_control_flags_03000940.winout_lo = 0x3F;
        g_control_flags_03000940.winin_hi = 0x1F;
        g_control_flags_03000940.win1h_hi = x * 8;
        g_control_flags_03000940.win1v_hi = y * 8;
        g_control_flags_03000940.win1h_lo = (x + width) * 8;
        g_control_flags_03000940.win1v_lo = (y + height) * 8;
        g_control_flags_03000940.display |= 0x4000;
    }
}
