#ifndef OBJECT_ANIMATION_STATE_H
#define OBJECT_ANIMATION_STATE_H

#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;

typedef struct {
    u8 mode;
    u8 counter_limit;
    u8 counter_span;
    u8 counter;
    const u8 *frame_table;
    const u8 *sequence_table;
    u16 sequence_index;
    u16 step_index;
    u16 elapsed;
    u16 reverse_bound;
    u16 flags;
    u16 endpoint_countdown;
    const u8 *selected_frame;
} ObjectAnimationState;

enum {
    ANIMATION_TERMINAL = 0x0001,
    ANIMATION_BYPASS_COUNTER = 0x0008,
    ANIMATION_USE_COUNTER = 0x0010,
    ANIMATION_COUNTER_PASSED = 0x0020,
    ANIMATION_REVERSE_INDEX = 0x0040,
    ANIMATION_MARK_TERMINAL = 0x0100,
    ANIMATION_ZERO_RETURN_AT_END = 0x0200,
    ANIMATION_STOP_AT_END = 0x0400,
    ANIMATION_REPEAT_COUNTDOWN = 0x0800,
    ANIMATION_PAUSED = 0x1000,
    ANIMATION_COMPACT_FRAME_OFFSETS = 0x2000,
    ANIMATION_COMPACT_SEQUENCES = 0x4000,
};

#endif
