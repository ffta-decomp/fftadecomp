#include "graphics/dma.h"

enum {
    DMA_REQUEST_SINGLE_STATE = 0,
    DMA_REQUEST_SEQUENCE_STATE = 1,
    DMA_REQUEST_MODE1_DEFER = 1,
    DMA_REQUEST_FIXED_SOURCE = 2,
    DMA_CONTROL_ENABLE = 0x80000000u,
    DMA_CONTROL_WORD_SIZE_32 = 0x04000000u,
    DMA_CONTROL_FIXED_SOURCE = 0x01000000u,
};

/* Each variant keeps its queue append in place to match the retail call layout. */

/* Queue one immediate 16-bit DMA transfer descriptor. */
void QueueDmaCopy16(struct DmaRequest *request, u32 source, u32 destination,
                    u16 transfer_count)
{
    request->state = DMA_REQUEST_SINGLE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | DMA_CONTROL_ENABLE;
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Queue one immediate 32-bit DMA transfer descriptor. */
void QueueDmaCopy32(struct DmaRequest *request, u32 source, u32 destination,
                    u16 transfer_count)
{
    request->state = DMA_REQUEST_SINGLE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32);
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Store a 16-bit fill value. ProcessDmaQueue supplies its fixed-source slot. */
void QueueDmaFixedSource16(struct DmaRequest *request, u16 fill_value,
                           u32 destination, u16 transfer_count)
{
    request->state = DMA_REQUEST_SINGLE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER | DMA_REQUEST_FIXED_SOURCE;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_FIXED_SOURCE);
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Store a 32-bit fill value. ProcessDmaQueue supplies its fixed-source slot. */
void QueueDmaFixedSource32(struct DmaRequest *request, u32 fill_value,
                           u32 destination, u16 transfer_count)
{
    request->state = DMA_REQUEST_SINGLE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER | DMA_REQUEST_FIXED_SOURCE;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32 | DMA_CONTROL_FIXED_SOURCE);
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Queue a sequence of 16-bit transfers with source and destination strides. */
void QueueDmaSequence16(struct DmaRequest *request, u32 source, u32 destination,
                        u16 transfer_count, u16 burst_count, u16 source_stride_bytes,
                        u16 destination_stride_bytes)
{
    request->state = DMA_REQUEST_SEQUENCE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | DMA_CONTROL_ENABLE;
    request->remaining = burst_count;
    request->source_stride = source_stride_bytes;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Queue a sequence of 32-bit transfers with source and destination strides. */
void QueueDmaSequence32(struct DmaRequest *request, u32 source, u32 destination,
                        u16 transfer_count, u16 burst_count, u16 source_stride_bytes,
                        u16 destination_stride_bytes)
{
    request->state = DMA_REQUEST_SEQUENCE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32);
    request->remaining = burst_count;
    request->source_stride = source_stride_bytes;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Repeat a 16-bit fill value while advancing only the destination address. */
void QueueDmaFixedSequence16(struct DmaRequest *request, u16 fill_value,
                             u32 destination, u16 transfer_count, u16 burst_count,
                             u16 destination_stride_bytes)
{
    request->state = DMA_REQUEST_SEQUENCE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER | DMA_REQUEST_FIXED_SOURCE;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_FIXED_SOURCE);
    request->remaining = burst_count;
    request->source_stride = 0;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Repeat a 32-bit fill value while advancing only the destination address. */
void QueueDmaFixedSequence32(struct DmaRequest *request, u32 fill_value,
                             u32 destination, u16 transfer_count, u16 burst_count,
                             u16 destination_stride_bytes)
{
    request->state = DMA_REQUEST_SEQUENCE_STATE;
    request->flags = DMA_REQUEST_MODE1_DEFER | DMA_REQUEST_FIXED_SOURCE;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32 | DMA_CONTROL_FIXED_SOURCE);
    request->remaining = burst_count;
    request->source_stride = 0;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueueHead == 0) {
        gDmaQueueHead = request;
    } else {
        struct DmaRequest *tail = gDmaQueueHead;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}
