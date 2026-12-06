/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08009728.c
 * Original SHA-256: f3ddb01344150edb4ed68f38a356620d07b73264d9b2fa24c53cbd946aa6c2d9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 08009728..0800975C: 52 bytes. */
void func_08009728(void)
{
    g_control_flags_03000940.display &= ~0x2000;
    g_control_flags_03000940.win0h_hi = 0;
    g_control_flags_03000940.win0v_hi = 0;
    g_control_flags_03000940.win0h_lo = 0;
    g_control_flags_03000940.win0v_lo = 0;
}
