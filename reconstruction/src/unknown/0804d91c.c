/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804D91C.c
 * Original SHA-256: 15d855eadcdc6bd245ad7f9897136c07d9052288ee67882d825bdea6f8ea558a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* Complete [0x0804D91C, 0x0804D9D0): 180 bytes including literal pools. */
void func_0804D91C(u8 x, u8 y, u8 width, u8 height)
{
    if (x == 0 && width == 0 && height == 0) {
        g_control_flags_03000940.display &= 0xDFFF;
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.win0v_lo = 0;
        g_control_flags_03000940.winout_lo = 0;
        g_control_flags_03000940.winin_lo = 0;
    } else {
        g_control_flags_03000940.winout_lo = 0x3F;
        g_control_flags_03000940.winin_lo = 0x1F;
        g_control_flags_03000940.win0h_hi = x << 3;
        g_control_flags_03000940.win0v_hi = y << 3;
        g_control_flags_03000940.win0h_lo = (x + width) << 3;
        g_control_flags_03000940.win0v_lo = (y + height) << 3;
        g_control_flags_03000940.display |= 0x2000;
    }
}
