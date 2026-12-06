/* Upstream reuse/adaptation: shubshub/fftadecomp contributors; aac1e1343862fc1cfc96148120ca2c6e1336334b; Parked/08145048/08145048.c. Includebindingonly. */
#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h"

typedef struct {
    u8 flags;
    u8 unknown_01[0x15];
    u8 field_16;
    u8 unknown_17;
    u8 mode;
    u8 unknown_19;
    u8 field_1A;
} AudioTrackParameterState;

/* Complete [0x08145048, 0x08145062): 26 bytes, 13 instructions. */
/* Native R0 context is preserved through this stackless leaf and returned
 * unchanged through its wrapper callbacks. All field operations remain C. */
void *ResetAudioTrackParameterState(void *incoming_context,
                                   AudioTrackParameterState *incoming_state)
    __asm__("func_08145048");

__attribute__((naked))
void *ResetAudioTrackParameterState(void *incoming_context, AudioTrackParameterState *incoming_state)
{
    register void *context asm("r0") = incoming_context;
    register AudioTrackParameterState *state asm("r1") = incoming_state;
    register u32 flags asm("r3");
    u32 mask = 0;

    state->field_16 = mask;
    state->field_1A = mask;
    mask = state->mode;
    switch (mask) {
    case 0:
        mask = 12;
        break;
    default:
        mask = 3;
        break;
    }
    /* Actual byte read/OR/write interval; R1 is the preserved state input. */
    flags = state->flags;
    flags |= mask;
    asm ("" : "+r" (flags));
    state->flags = flags;
    asm ("" : "+r" (context));
    asm volatile ("bx lr" : : "r" (context), "r" (state) : "memory");
    return context;
}
