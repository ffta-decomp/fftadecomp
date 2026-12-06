#ifndef FFTA_DMA_QUEUE_H
#define FFTA_DMA_QUEUE_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Layout is verified by instruction offsets; some field roles are inferred. */
struct DmaRequest {
    u8 state;
    u8 flags;
    u16 unused02;
    u32 source;
    u32 destination;
    u32 control;
    u16 remaining;
    u16 source_stride;
    u16 destination_stride;
    u16 unused16;
    struct DmaRequest *next;
};

extern struct DmaRequest *gDmaQueueHead;
extern u16 gDmaProcessMode;
extern u32 gDmaFixedSourceValue;

/* Software shadow of one DMA channel's source, destination, and control. */
struct DmaChannelState {
    u32 source;
    u32 destination;
    u32 control;
    u8 state;
    u8 flags;
    u16 unused0e;
};

extern struct DmaChannelState gDmaActiveChannels[4];
extern struct DmaChannelState gDmaPendingChannels[4];
extern u16 gDmaChannelBusy[4];
extern volatile u32 * const gDmaHardwareChannels[4];
extern volatile u32 * const gDmaWaitHardwareChannels[4];

void StopCompletedDmaChannels(void);
void InitializeDmaChannels(void);
void ProcessDmaChannelShadows(void);
void ProcessDmaQueue(void);
void WaitForDmaChannelIdle(u32 channel);
void DisableDmaChannel(u32 channel);
void StageDmaChannelTransfer(u32 channel, u32 source, u32 destination,
                             u32 control);
int TryStageDmaTransfer(u32 source, u32 destination, u32 control);
void CancelDmaChannel(u32 channel);
int TryStartDmaFill32(u32 value, u32 destination, u32 count);
int TryStartDmaFill16(u16 value, u32 destination, u32 count);
int TryStartDmaCopy32(u32 source, u32 destination, u16 count);
int TryStartDmaCopy16(u32 source, u32 destination, u16 count);

void QueueDmaCopy16(struct DmaRequest *request, u32 source, u32 destination,
                    u16 count);
void QueueDmaCopy32(struct DmaRequest *request, u32 source, u32 destination,
                    u16 count);
void QueueDmaFixedSource16(struct DmaRequest *request, u16 source,
                           u32 destination, u16 count);
void QueueDmaFixedSource32(struct DmaRequest *request, u32 source,
                           u32 destination, u16 count);
void QueueDmaSequence16(struct DmaRequest *request, u32 source, u32 destination,
                        u16 count, u16 remaining, u16 source_stride,
                        u16 destination_stride);
void QueueDmaSequence32(struct DmaRequest *request, u32 source, u32 destination,
                        u16 count, u16 remaining, u16 source_stride,
                        u16 destination_stride);
void QueueDmaFixedSequence16(struct DmaRequest *request, u16 source,
                             u32 destination, u16 count, u16 remaining,
                             u16 destination_stride);
void QueueDmaFixedSequence32(struct DmaRequest *request, u32 source,
                             u32 destination, u16 count, u16 remaining,
                             u16 destination_stride);

#endif


typedef signed short s16;
typedef signed int s32;
struct WorkspaceRecord {
    const void *asset;
    const u32 *definition;
    s16 value;
    u8 digits[4];
    u16 field14, field16;
    u8 unknown18[6];
    const u8 *stream;
    u8 positive, enabled, mode, unknown31;
    s16 x, height, y;
    u16 screen_x, screen_y, depth;
};
struct DefinitionSlot { u16 mode, age; };
struct WorkspaceDescriptor {
    const u32 *definition;
    const void *asset;
    u16 tile_offset, byte_count;
};
struct Workspace {
    u8 unknown0[16];
    struct DmaRequest transfers[2];
    u8 transfer_cursor, unknown73;
    u16 tile_base;
    u8 *buffer;
};
typedef char DmaSize[sizeof(struct DmaRequest) == 28 ? 1 : -1];
typedef char WorkspaceSize[sizeof(struct Workspace) == 80 ? 1 : -1];
typedef char DescriptorSize[sizeof(struct WorkspaceDescriptor) == 12 ? 1 : -1];
typedef char RecordSize[(sizeof(struct WorkspaceRecord) == 44) ? 1 : -1];
extern const struct WorkspaceDescriptor gWorkspaceDescriptors[];
extern const u32 gNumericWorkspaceDefinition[];
extern const u8 gNumericWorkspaceAsset[];
extern void ProjectBattlePoint(s16, s16, s16, u16 *, u16 *, u16 *);

void CoreConsumer_000A8BC4(void *unused_container,
        struct WorkspaceRecord *record, s16 value, s16 x, s16 height, s16 y,
        s32 mode_arg, struct DefinitionSlot *slots_arg, struct Workspace *workspace_arg)
{
    struct { u16 *screen_y; u16 *depth; } projection_outgoing;
    s32 magnitude;
    u16 *screen_x;
    u16 *screen_y;
    u16 *depth;
    s32 index;
    struct DefinitionSlot *slot;
    register s32 mode __asm__("r8") = mode_arg;
    register struct DefinitionSlot *slots __asm__("r10");
    struct Workspace *workspace;
    register u32 enabled_value __asm__("r6");
    register u32 initial_clear __asm__("r4");
    /* These are three independently captured incoming words, in native
     * order. Only the addressable workspace requires a low register. */
    {
        /* This incoming stack word is copied through R7 to SL before the
         * next stack word initializes the workspace pointer. It is dead
         * before workspace R7 is live; R7 is not reserved for the function. */
        register struct DefinitionSlot *incoming_slots __asm__("r7") = slots_arg;
        __asm__("" : "+r" (incoming_slots));
        slots = incoming_slots;
    }
    workspace = workspace_arg;
    __asm__("" : "+r" (mode), "+r" (slots), "+l" (workspace));
    enabled_value = 1;
    __asm__("" : "+r" (enabled_value));
    record->enabled = enabled_value;
    initial_clear = 0;
    __asm__("" : "+r" (initial_clear));
    record->x = x;
    record->height = height;
    record->y = y;
    magnitude = value;
    if (value < 0)
        magnitude = -value;
    record->value = magnitude;
    record->mode = mode;
    record->positive = initial_clear;
    switch (mode) {
    case 0:
    case 1: {
        register s32 written __asm__("r9");
        s32 remainder, divisor, pass;
        u8 *digit;
        if (value >= 0)
            record->positive = enabled_value;
        record->definition = gNumericWorkspaceDefinition;
        record->asset = gNumericWorkspaceAsset;
        written = 0;
        __asm__("" : "+r" (written));
        remainder = record->value;
        divisor = 100;
        {
            /* Native C22..C38 reuses the real screen-X address as the
             * destructive digits cursor, 38 - 28 = 10 bytes from record. */
            register u16 *numeric_screen_x __asm__("r4") = &record->screen_x;
            __asm__("" : "+r" (numeric_screen_x));
            screen_x = numeric_screen_x;
            screen_y = &record->screen_y;
            depth = &record->depth;
            pass = 2;
            digit = (u8 *)numeric_screen_x - 28;
        }
        do {
            s32 quotient = remainder / divisor;
            remainder -= quotient * divisor;
            __asm__("" : "+r" (written));
            if (quotient != 0 || written != 0) {
                *digit++ = quotient;
                ++written;
                *digit = 255;
            }
            --pass;
            divisor /= 10;
        } while (pass >= 0);
        record->stream = (const u8 *)record->definition + record->definition[0];
        break;
    }
    /* Original backward cache-hit edge enters this shared exit block. */
cache_hit:
        slot->age = 0;
        record->value = index;
        goto project;
    default: {
        register s32 selected __asm__("r3");
        s32 oldest;
        u8 *transfer_cursor;
        u32 first_mode;
        register u16 *tile_base_ptr __asm__("r9");
        register u32 cursor_clear __asm__("sl");
        register const struct WorkspaceDescriptor *descriptor __asm__("r3");
        s32 descriptor_twice;
        register s32 descriptor_scale __asm__("ip");
        {
            register const u8 *definition_base __asm__("r3") = (const u8 *)gWorkspaceDescriptors;
            register const u8 *asset_base __asm__("r1");
            register s32 byte_offset __asm__("r0");
            __asm__("" : "+r" (definition_base));
            descriptor_twice = mode * 2;
            byte_offset = (descriptor_twice + mode) * 4;
            __asm__("" : "+r" (byte_offset));
            record->definition = *(const u32 * const *)((u32)byte_offset + (u32)definition_base);
            asset_base = definition_base + 4;
            __asm__("" : "+r" (asset_base));
            record->asset = *(const void * const *)((u32)byte_offset + (u32)asset_base);
        }
        record->stream = (const u8 *)record->definition + record->definition[0];
        index = 0;
        __asm__("" : "+l" (index));
        /* The initial table calculation has consumed its low temporary. The
         * native cache phase keeps a separate doubled-selector snapshot. */
        descriptor_scale = descriptor_twice;
        __asm__("" : "+r" (descriptor_scale));
        /* Each native capture ends at its own outgoing-object spill.
         * These initialized words do not occupy their registers at the call. */
        {
            register u16 *captured_x __asm__("r1") = &record->screen_x;
            __asm__("" : "+r" (captured_x));
            screen_x = captured_x;
        }
        {
            register u16 *captured_y __asm__("r3") = &record->screen_y;
            __asm__("" : "+r" (captured_y));
            screen_y = captured_y;
        }
        {
            register u16 *captured_depth __asm__("r4") = &record->depth;
            __asm__("" : "+r" (captured_depth));
            depth = captured_depth;
        }
        goto cache_test;
cache_scan: {
            /* Retail adds the scaled byte offset before the actual base.
             * agbcc canonicalizes pointer+integer as pointer-first; preserve
             * the unsigned 32-bit address operation without a raw address. */
            slot = (struct DefinitionSlot *)((u32)(index * sizeof(*slots)) + (u32)slots);
            if (slot->mode == mode)
                goto cache_hit;
        }
        ++index;
cache_test:
        if (index <= 1)
            goto cache_scan;
        oldest = 0;
        selected = 0;
        /* Actual selected ordinal spans only the no-call cache scan and
         * commit; its final consumer is record->value, before DMA setup. */
        __asm__("" : "+r" (selected));
        index = 0;
        /* Only this initial halfword value crosses the address setup. The
         * scan iterator is still born separately on the nonzero arm. */
        {
            /* Native copies SL to R1 for this one halfword read. The lookup
             * pointer dies here, before cursor/tile-base address setup. */
            register const struct DefinitionSlot *first_slot __asm__("r1") = slots;
            __asm__("" : "+r" (first_slot));
            first_mode = first_slot->mode;
            __asm__("" : "+l" (first_mode));
        }
        transfer_cursor = &workspace->transfer_cursor;
        __asm__("" : "+l" (transfer_cursor));
        /* This actual field address survives both scan outcomes in R9;
         * the table symbol is rematerializable, not its replacement. */
        tile_base_ptr = &workspace->tile_base;
        __asm__("" : "+r" (tile_base_ptr));
        if (first_mode != 0) {
            slot = slots;
            __asm__("" : "+l" (slot));
            do {
                if (slot->age > oldest) {
                    selected = index;
                    oldest = slot->age;
                }
                ++slot;
                ++index;
                if (index > 1)
                    break;
                if (slot->mode == 0) {
                    selected = index;
                    break;
                }
            } while (1);
        }
        {
            /* Original two-instruction address formation reuses its scaled
             * ordinal in R0; this pointer ends after the two cache writes. */
            register struct DefinitionSlot *selected_slot __asm__("r0") = &slots[selected];
            __asm__("" : "+r" (selected_slot));
            cursor_clear = 0;
            __asm__("" : "+r" (cursor_clear));
            selected_slot->mode = mode;
            selected_slot->age = 0;
            record->value = selected;
        }
        /* Keep the actual doubled selector through both cache scans. The
         * descriptor sum is formed here, after the cache updates. */
        __asm__ __volatile__("" : "+r" (descriptor_scale));
        descriptor = (const struct WorkspaceDescriptor *)((const u8 *)gWorkspaceDescriptors +
                              ((descriptor_scale + mode) * 4));
        /* The real descriptor survives from its address calculation to the
         * final byte-count halfword, which becomes QueueDmaCopy32 arg R3. */
        __asm__("" : "+r" (descriptor));
        {
            u32 source_offset = (u32)descriptor->tile_offset << 5;
            u32 slot_tiles = record->value * 9;
            struct DmaRequest *request = &workspace->transfers[*transfer_cursor];
            u32 source = (u32)(workspace->buffer + source_offset);
            u32 destination;
            u16 words;
            /* Native adds the ten-tile bias to this real scaled slot before
             * the separately observed workspace tile-base halfword. */
            slot_tiles += 10;
            __asm__("" : "+r" (slot_tiles));
            destination = (slot_tiles + *tile_base_ptr) << 5;
            {
                /* Original final address ADD: real byte offset R2 and the
                 * MMIO bank base R7. No load/body/pool is hidden here. */
                register u32 vram_bank __asm__("r7") = 0x06010000;
                __asm__("add %0, %0, %1" : "+l" (destination)
                        : "l" (vram_bank) : "cc");
            }
            words = descriptor->byte_count >> 2;
            QueueDmaCopy32(request, source, destination, words);
        }
        ++*transfer_cursor;
        if (*transfer_cursor > 1) {
            register u32 reset_value __asm__("r0") = cursor_clear;
            /* Native D6E retains this actual fullword zero in R0 only
             * through D70's byte store. No unused value or scratch clobber. */
            __asm__("" : "+r" (reset_value));
            *transfer_cursor = reset_value;
        }
        break;
    }
    }
project:
    record->field16 = 0;
    record->field14 = 0;
    /* Actual signed-halfword ABI producers and the real two outgoing words.
     * No C halfword re-promotion occurs between these loads and the call. */
    {
        register s32 projection_x __asm__("r0");
        register s32 projection_height __asm__("r1");
        register s32 projection_y __asm__("r2");
        __asm__ __volatile__(
            "mov r1, #32\n\tldrsh %0, [%3, r1]\n\t"
            "mov r2, #34\n\tldrsh %1, [%3, r2]\n\t"
            "mov r3, #36\n\tldrsh %2, [%3, r3]"
            : "=&r" (projection_x), "=&r" (projection_height), "=&r" (projection_y)
            : "l" (record), "m" (record->x), "m" (record->height), "m" (record->y)
            : "r3", "cc");
        {
            register u16 *screen_y_argument __asm__("r4") = screen_y;
            __asm__("" : "+r" (screen_y_argument));
            projection_outgoing.screen_y = screen_y_argument;
        }
        {
            register u16 *depth_argument __asm__("r7") = depth;
            __asm__("" : "+r" (depth_argument));
            projection_outgoing.depth = depth_argument;
        }
        __asm__ __volatile__("ldr r3, %3\n\tbl ProjectBattlePoint"
            : "+r" (projection_x), "+r" (projection_height), "+r" (projection_y)
            : "m" (screen_x), "m" (projection_outgoing.screen_y),
              "m" (projection_outgoing.depth)
            : "r3", "ip", "lr", "cc", "memory");
    }
    {
        /* Original reads height first, adds X in the full working word,
         * then retains that partial sum while the final Y halfword is read. */
        register u32 partial __asm__("r1") = (u16)record->height;
        __asm__("" : "+r" (partial));
        partial += (u16)record->x;
        __asm__("" : "+r" (partial));
        record->depth = (u16)record->y + partial;
    }
}
