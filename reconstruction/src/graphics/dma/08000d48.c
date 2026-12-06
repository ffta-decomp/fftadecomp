#include "graphics/dma.h"

enum {
    DMA_SHADOW_IDLE = 0,
    DMA_SHADOW_STAGED = 1,
    DMA_SHADOW_CANCEL = 2,
    DMA_SHADOW_DEFER_IN_MODE1 = 0x80,
    DMA_STAGED_CONTROL_MASK = 0xa2000000u
};

/* Populate the pending shadow only when the channel's busy slot is clear. */
void StageDmaChannelTransfer(u32 channel, u32 source, u32 destination,
                             u32 control)
{
    if (gDmaChannelBusy[channel] == 0) {
        u32 dma_control = control | DMA_STAGED_CONTROL_MASK;
        gDmaPendingChannels[channel].source = source;
        gDmaPendingChannels[channel].destination = destination;
        gDmaPendingChannels[channel].control = dma_control;
        gDmaPendingChannels[channel].state = DMA_SHADOW_STAGED;
        gDmaPendingChannels[channel].flags = DMA_SHADOW_DEFER_IN_MODE1;
    }
}

/* Mark a pending channel for cancellation when its active slot is occupied. */
void CancelDmaChannel(u32 channel)
{
    if (gDmaActiveChannels[channel].state != DMA_SHADOW_IDLE) {
        gDmaPendingChannels[channel].state = DMA_SHADOW_CANCEL;
        gDmaPendingChannels[channel].flags |= DMA_SHADOW_DEFER_IN_MODE1;
    }
}
