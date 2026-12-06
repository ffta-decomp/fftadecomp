/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08031674.c
 * Original SHA-256: 8febad157040610f81848e8c4b4549a8b85bad94f320d2c95349f775d6d920e2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

extern u8 data_030027A4;

/* Complete [0x08031674, 0x08031698): 36 bytes, including two literal words. */
void func_08031674(void)
{
    data_030027A4 = 0xFD;
    g_control_flags_03000940.bldcnt_lo = 0x42;
    g_control_flags_03000940.bldcnt_hi = 1;
}
