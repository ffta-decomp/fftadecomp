#include "abi/upstream/shubshub/headers-a750d262f7f6/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp; commit 2a176d9897f1543b5742d0a2825214a4484c0649; src/081379F0.c; SHA256 539a2548a004cb64f9761fc836916423f0d288bca3e20906c89efc960b19fc38; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete target: [0x081379F0, 0x08137A7C), 140 bytes. */
void func_081379F0(u16 duration, u16 elapsed, u8 first_low, u8 first_high,
                   u8 last_low, u8 last_high)
{
    if (duration <= elapsed) {
        g_control_flags_03000940.bldalpha_lo = last_low;
        g_control_flags_03000940.bldalpha_hi = last_high;
    } else {
        g_control_flags_03000940.bldalpha_lo =
            first_low + (last_low - first_low) * elapsed / duration;
        g_control_flags_03000940.bldalpha_hi =
            first_high + (last_high - first_high) * elapsed / duration;
    }
}
