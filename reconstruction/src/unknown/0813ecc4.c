/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813ECC4.c
 * Original SHA-256: 817e9cb68d1c646345aff818d1219815c3aa08148713da8800adf8fe1ec91a4e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* Complete [0x0813ECC4, 0x0813ED14): 80 bytes, including both literal words. */
void func_0813ECC4(u16 first, u16 second)
{
    if (first >= second) {
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 16;
    } else {
        g_control_flags_03000940.bldalpha_hi = (second * 16) / first;
        g_control_flags_03000940.bldalpha_lo =
            16 - g_control_flags_03000940.bldalpha_hi;
    }
}
