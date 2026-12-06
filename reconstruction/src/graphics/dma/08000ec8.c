#include "graphics/dma.h"

enum {
    DMA_NON_CARTRIDGE_ADDRESS_MAX = 0x07ffffff,
    DMA_SHADOW_IDLE = 0,
    DMA_SHADOW_CANCEL = 2,
    DMA_CONTROL_ENABLE = 0x80000000u,
    DMA_CONTROL_WORD_SIZE_32 = 0x04000000u
};

/* Program one immediate 32-bit DMA transfer on a usable channel. */
int TryStartDmaCopy32(u32 source, u32 destination, u16 count)
{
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
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0) {
        u32 control = (u32)count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32);
        volatile u32 *hardware = gDmaHardwareChannels[selected];
        hardware[0] = source;
        hardware[1] = destination;
        hardware[2] = control;
    }
    return selected;
}
