#include "graphics/dma.h"

enum { DMA_SHADOW_ACTIVE = 3 };

extern void WaitForDmaChannelIdle(u32 channel);

/* Disable unreserved active DMA slots, then wait for each channel to be idle. */
void StopCompletedDmaChannels(void)
{
    struct DmaChannelState *active = gDmaActiveChannels;
    int channel = 0;
    u16 *busy = gDmaChannelBusy;
    volatile u32 * const *hardware = gDmaHardwareChannels;

    for (; channel <= 3; busy++, hardware++, channel++, active++) {
        if (*busy == 0 && active->state == DMA_SHADOW_ACTIVE) {
            (*hardware)[2] = 0;
            WaitForDmaChannelIdle(channel);
        }
    }
}
