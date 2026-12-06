#include "graphics/animation.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08010AFC.c; SHA256 71b6a1790a941b56c2651b22bc52c1cc8a27710bb99a7b5177051705af034e1c; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete [0x08010AFC, 0x08010D2C): 560 bytes, 269 instructions. */
/* Advance a sprite's blink and step timers by one tick.  Returns 0 only when
 * the sprite has just stopped with flag 0x200 set: func_08010DD0, the one
 * caller, unlinks the sprite on 0. */

/* Flag 0x20 is the hidden phase of a blink: func_08011690 skips a sprite that
 * has it set together with 8 or 0x10.  func_080111CC sets blink_on and
 * blink_off with flag 0x10; func_0801121C sets repeats with flag 0x800. */
typedef struct ObjectAnimationTimerView {
    u8 active;
    u8 blink_on;
    u8 blink_off;
    u8 blink_elapsed;
    const u8 *data;
    const u8 *frames;
    u16 frame;
    s16 index;
    s16 elapsed;
    u16 frame_count;
    u16 flags;
    s16 repeats;
} ObjectAnimationTimerView;

/* A frame is a step count followed by its steps.  Frames are not aligned in
 * the frame data: the halfwords are read bytewise.  Flag 0x4000 selects the
 * frames with byte-sized steps. */
typedef struct __attribute__((packed)) {
    u16 count;
    struct __attribute__((packed)) {
        u8 cell;
        u8 duration;
    } steps[0];
} CompactAnimationSequence;

typedef struct __attribute__((packed)) {
    u16 count;
    struct __attribute__((packed)) {
        u16 cell;
        u16 duration;
    } steps[0];
} WideAnimationSequence;

/* Declared as in src/0801093C.c, which records why index is s16 here. */
extern u16 CountObjectAnimationSteps(ObjectAnimationTimerView *sprite, s16 index, u16 format)
    __asm__("func_0801075C");

/* -1 selects the sprite's own frame or step, as in func_0801075C. */
static inline s32 get_duration(ObjectAnimationTimerView *sprite, s16 frame, s16 index)
{
    if (frame == -1)
        frame = sprite->frame;
    if (index == -1)
        index = sprite->index;
    if (sprite->flags & ANIMATION_COMPACT_SEQUENCES) {
        const CompactAnimationSequence *compact = (const CompactAnimationSequence *)
            (sprite->frames + ((const u16 *)sprite->frames)[frame]);

        return compact->steps[index].duration;
    } else {
        const WideAnimationSequence *wide = (const WideAnimationSequence *)
            (sprite->frames + ((const u32 *)sprite->frames)[frame]);

        return wide->steps[index].duration;
    }
}

u32 UpdateObjectAnimationState(ObjectAnimationTimerView *sprite) __asm__("func_08010AFC");

u32 UpdateObjectAnimationState(ObjectAnimationTimerView *sprite)
{
    u32 result = 1;
    u16 length;
    s16 count;
    s16 index;
    s32 duration;
    u32 stop;
    u32 restart;
    s16 previous;

    if (sprite->flags & ANIMATION_BYPASS_COUNTER) {
        sprite->flags ^= ANIMATION_COUNTER_PASSED;
    } else if (sprite->flags & ANIMATION_USE_COUNTER) {
        sprite->blink_elapsed++;
        if (sprite->blink_elapsed <= sprite->blink_on)
            sprite->flags &= ~ANIMATION_COUNTER_PASSED;
        else
            sprite->flags |= ANIMATION_COUNTER_PASSED;
        if (sprite->blink_elapsed == sprite->blink_on + sprite->blink_off)
            sprite->blink_elapsed = 0;
    }

    if (sprite->active == 2)
        return result;
    if (sprite->flags & ANIMATION_PAUSED)
        return result;
    if (sprite->flags & 6)
        return result;

    length = CountObjectAnimationSteps(sprite, -1, 0);
    count = sprite->frame_count;
    index = sprite->index;
    if (sprite->flags & ANIMATION_REVERSE_INDEX)
        index = count - index - 1;
    duration = get_duration(sprite, -1, index);
    sprite->elapsed++;
    if (sprite->elapsed < duration)
        return result;

    stop = 0;
    restart = 0;
    sprite->elapsed = 0;
    previous = sprite->index;
    sprite->index++;
    if (sprite->index == length) {
        if (sprite->flags & ANIMATION_STOP_AT_END) {
            stop = 1;
        } else if (sprite->flags & ANIMATION_REPEAT_COUNTDOWN) {
            if (sprite->repeats > 0)
                sprite->repeats--;
            if (sprite->repeats == 0) {
                sprite->flags &= ~ANIMATION_REPEAT_COUNTDOWN;
                stop = 1;
            } else {
                restart = 1;
            }
        } else {
            stop = 1;
        }
    } else if (sprite->index == length - 1) {
        if (get_duration(sprite, -1, count - 1) == 999) {
            if (sprite->flags & ANIMATION_STOP_AT_END)
                stop = 1;
            else
                restart = 1;
        }
    }

    if (restart) {
        sprite->index = 0;
    } else if (stop == 1) {
        sprite->index = previous;
        sprite->active = 2;
        if (sprite->flags & ANIMATION_MARK_TERMINAL)
            sprite->flags |= ANIMATION_TERMINAL;
        if (sprite->flags & ANIMATION_ZERO_RETURN_AT_END)
            result = 0;
    }
    return result;
}
