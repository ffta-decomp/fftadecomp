#include "abi/upstream/shubshub/headers-d792c2fd6fe78c51-raw/control_flags.h"

/* LCD MOSAIC low-byte shadow; 255 preserves that dimension. */
void RemainingBand43_000D4DA0(u8 low, u8 high)
{
    if (low != 255) {
        g_control_flags_03000940.mosaic_lo &= 0xf0;
        g_control_flags_03000940.mosaic_lo |= low;
    }
    if (high != 255) {
        g_control_flags_03000940.mosaic_lo &= 0x0f;
        g_control_flags_03000940.mosaic_lo |= (u32)high << 4;
    }
}
