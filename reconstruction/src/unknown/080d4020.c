/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D4020.c
 * Original SHA-256: cdf90489e533b6aa25644762d40fcee436c93a55577126b179e1386811482784
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 0x080D4020..0x080D4038: 24 bytes. */
void func_080D4020(void)
{
    g_control_flags_03000940.bldcnt_lo = 0;
    g_control_flags_03000940.bldcnt_hi = 0;
}
