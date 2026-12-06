/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08122C6C.c
 * Original SHA-256: 6ca3b5fb1bd163ecbb96b577861a56c97ff36611412a55dd0f43795d398901f1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 08122C6C..08122CA8 (60 bytes) */
int func_08122C6C(void)
{
    g_control_flags_03000940.bldcnt_lo = (g_control_flags_03000940.bldcnt_hi = 0);
    g_control_flags_03000940.bldalpha_lo = (g_control_flags_03000940.bldalpha_hi = 0);
    return 0x100;
}
