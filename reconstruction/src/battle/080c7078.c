/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080C7078.c
 * Original SHA-256: 2b67e317482bd570ca71b7d06e0c69eb9d4d8969e7ba0e474df6b03206a05ae7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete target: [0x080C7078, 0x080C71B2), 314 bytes, including the
// jump table and literal pools.

typedef struct {
    void *context;
    u8 unknown_04[4];
    void *buffer;
    u8 unknown_0C[4];
    u16 width;
    u16 mode;
    u8 unknown_14;
    u8 index;
    u8 blocks;
    u8 unknown_17;
    u16 command;
    u16 count;
    u16 commands[34];
} CommandQueue080C5D60;

typedef struct {
    void *context;
    CommandQueue080C5D60 queue;
    u16 phase;
} State080C7078;

typedef struct {
    u8 unknown_00[0xAC];
    u8 count;
    u8 unknown_AD;
    u8 flags;
} InputState;

typedef struct {
    u8 unknown_00[2];
    u8 mode;
    u8 unknown_03[0x11D];
    u16 busy;
    u16 ticks;
} SystemState;

extern InputState data_02015738;
extern SystemState data_030028A0;
extern const char gAiCommandDataRequest[] __asm__("data_08149A70");
extern const char gAiCommandDataAcknowledgement[] __asm__("data_08149A7C");
extern void ResetLinkExchangeBuffers(void) __asm__("func_08005028");
extern s32 AdvanceLinkStringHandshake(const char *first, const char *second) __asm__("func_08003B1C");
extern s32 PollLinkPortStability(void) __asm__("func_08004D68");
extern void InitializeLinkCommandQueue(CommandQueue080C5D60 *queue, void *context,
                         u16 width, u8 mode) __asm__("func_080C5D60");
extern u8 PollLinkCommandQueue(void *context) __asm__("func_080C5F94");
extern void ReleaseGlobalPoolAllocation(void *allocation) __asm__("func_08022854");

static inline u8 IsAiCommandExchangeBlocked(void)
{
    if (data_02015738.flags & 0x40) {
        if (data_02015738.flags & 0x80)
            return PollLinkPortStability() != 1;
        return 0;
    }
    if (((data_02015738.flags & 0x20) || data_02015738.count > 13) &&
        (data_030028A0.busy != 0 ||
         (data_030028A0.mode != 3 && data_030028A0.ticks > 16)))
        return 1;
    if (data_02015738.flags & 8)
        return 1;
    return 0;
}

static inline u8 PollAiCommandExchangeQueue(void *context)
{
    if (IsAiCommandExchangeBlocked())
        return 2;
    return PollLinkCommandQueue(context);
}

enum AiCommandDataExchangePhase {
    AI_EXCHANGE_RESET_LINK = 0,
    AI_EXCHANGE_WAIT_DATA_HANDSHAKE = 1,
    AI_EXCHANGE_INITIALIZE_QUEUE = 2,
    AI_EXCHANGE_POLL_QUEUE = 3,
    AI_EXCHANGE_COMPLETE = 4,
};

u8 StepAiCommandDataExchange(State080C7078 *state, u8 mode) __asm__("func_080C7078");
u8 StepAiCommandDataExchange(State080C7078 *state, u8 mode)
{
    CommandQueue080C5D60 *queue;

    switch (state->phase) {
    case AI_EXCHANGE_RESET_LINK:
        ResetLinkExchangeBuffers();
        state->phase = AI_EXCHANGE_WAIT_DATA_HANDSHAKE;
        break;
    case AI_EXCHANGE_WAIT_DATA_HANDSHAKE:
        if (AdvanceLinkStringHandshake(gAiCommandDataRequest, gAiCommandDataAcknowledgement))
            state->phase = AI_EXCHANGE_INITIALIZE_QUEUE;
        break;
    case AI_EXCHANGE_INITIALIZE_QUEUE:
        if (mode)
            InitializeLinkCommandQueue(&state->queue, state->context, 0x18, 0);
        else
            InitializeLinkCommandQueue(&state->queue, state->context, 0x18, 1);
        state->phase = AI_EXCHANGE_POLL_QUEUE;
        break;
    case AI_EXCHANGE_POLL_QUEUE:
        if (PollAiCommandExchangeQueue(&state->queue) == 0) {
            queue = &state->queue;
            if (queue->buffer) {
                ReleaseGlobalPoolAllocation(queue->buffer);
                queue->buffer = 0;
            }
            state->phase = AI_EXCHANGE_COMPLETE;
        }
        break;
    case AI_EXCHANGE_COMPLETE:
        return 0;
    }
    return 1;
}
