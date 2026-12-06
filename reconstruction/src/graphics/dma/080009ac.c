#include "graphics/dma.h"

enum {
    DMA_NON_CARTRIDGE_ADDRESS_MAX = 0x07ffffff,
    DMA_SHADOW_IDLE = 0,
    DMA_SHADOW_CANCEL = 2,
    DMA_SHADOW_STAGED = 1,
    DMA_SHADOW_DEFER_IN_MODE1 = 0x80,
    DMA_STAGED_CONTROL_MASK = 0xa2000000u
};

/* Find a channel permitted for these addresses and stage its register shadow. */
int TryStageDmaTransfer(u32 source, u32 destination, u32 control)
{
    /* The cartridge ROM mapping begins at the next address, 0x08000000. */
    const u32 low_address_limit = DMA_NON_CARTRIDGE_ADDRESS_MAX;
    int channel;
    int selected;

    if (destination > low_address_limit) {
        channel = 3;
    } else {
        channel = 0;
        if (source > low_address_limit) {
            channel = 1;
        }
    }

    for (; channel <= 3; channel++) {
        if (gDmaChannelBusy[channel] == 0 &&
            (gDmaPendingChannels[channel].state == DMA_SHADOW_IDLE ||
             gDmaPendingChannels[channel].state == DMA_SHADOW_CANCEL)) {
            selected = channel;
            /* Skip the no-channel sentinel once a usable slot is found. */
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0 && gDmaChannelBusy[selected] == 0) {
        u32 dma_control = control | DMA_STAGED_CONTROL_MASK;
        gDmaPendingChannels[selected].source = source;
        gDmaPendingChannels[selected].destination = destination;
        gDmaPendingChannels[selected].control = dma_control;
        gDmaPendingChannels[selected].state = DMA_SHADOW_STAGED;
        gDmaPendingChannels[selected].flags = DMA_SHADOW_DEFER_IN_MODE1;
    }
    return selected;
}
