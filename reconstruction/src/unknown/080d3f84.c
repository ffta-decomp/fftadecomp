/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D3F84.c
 * Original SHA-256: bd575eb7a2ba31f9008d204a13e193e1579513f17407a0081e0af3b0d703bda2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

struct BlendState080D3F84 {
    u8 unknown_00[5];
    u8 effect;
    u8 first_targets;
    u8 second_targets;
};

extern struct BlendState080D3F84 *func_08005BFC(void *task);

/* Complete [0x080D3F84, 0x080D3FC8): 68 bytes, 31 instructions. */
void func_080D3F84(void *task, u8 first_targets, u8 second_targets)
{
    struct BlendState080D3F84 *blend = func_08005BFC(task);

    if (first_targets != 0xFF)
        blend->first_targets = first_targets;
    if (second_targets != 0xFF)
        blend->second_targets = second_targets;
    g_control_flags_03000940.bldcnt_lo = (blend->effect << 6) | blend->first_targets;
    g_control_flags_03000940.bldcnt_hi = blend->second_targets;
}
