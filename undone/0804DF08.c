/* Upstream reuse/adaptation: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b
 * Parked/0804DF08/0804DF08.c, Git blob81de6b61feeb706627728cb3d665c2a30d4692eb.
 * Ordinary unmodified control already compiled as worker5 T26; reused, not rebuilt.
 * Worker5 T27 byte-offset adaptation retained; worker4 T28 adds actual ordinal lifetime.
 */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"

typedef struct {
    s16 time;
    u8 first;
    u8 second;
} BlendKeyframe;

typedef struct {
    BlendKeyframe keys[2];
    s16 cursor;
} BlendState;

extern BlendState *func_0804CAB0(void);

u8 CoreRegion_0004DF08(void)
{
    BlendState *blend = func_0804CAB0();
    BlendKeyframe *current;
    BlendKeyframe *next;
    register s32 index asm("r2")=0;
    register s32 following_index asm("r3");
    u32 following_offset = sizeof(BlendKeyframe);

    /* Original entry jumps to key selection at the loop condition; the
     * backwards edge from there enters interval comparison, then updates. */
    for (; ({
        asm("" : "+r"(index));
        current = &blend->keys[index];
        following_index=index+1;
        /* This actual next ordinal feeds both the signed bound and the
         * failure-path handoff; it is not the old index's destructive home. */
        asm("" : "+r"(following_index));
        next = following_index < 2
            ? (BlendKeyframe *)((u8 *)blend + following_offset) : 0;
        ({ register BlendKeyframe *interval_test asm("r6") = next;
           asm volatile ("" : "+r"(interval_test)); interval_test; });
    }); following_offset += sizeof(BlendKeyframe), index=following_index) {
        register s32 current_time asm("r0") = current->time;
        register BlendState *cursor_base asm("r5") = blend;
        register u32 cursor_offset asm("r6") = 8;
        register s32 cursor_value asm("r1");
        /* The original signed halfword load uses a short-lived low base and
         * offset. Every operand is an initialized actual address/value. */
        asm volatile ("" : "+r"(cursor_base), "+r"(cursor_offset)
                      : "r"(current_time));
        asm volatile ("ldrsh %0, [%1, %2]" : "=r"(cursor_value)
                      : "r"(cursor_base), "r"(cursor_offset),
                        "m"(cursor_base->cursor),
                        "r"(current_time));
        if (current_time <= cursor_value) {
            register BlendKeyframe *next_base asm("r5") = next;
            register u32 next_offset asm("r6") = 0;
            register s32 next_time asm("r0");
            asm volatile ("" : "+r"(next_base), "+r"(next_offset)
                          : "r"(cursor_value));
            asm volatile ("ldrsh %0, [%1, %2]" : "=r"(next_time)
                          : "r"(next_base), "r"(next_offset),
                            "m"(next_base->time),
                            "r"(cursor_value));
            if (cursor_value < next_time)
                break;
        }
    }
    if (current != 0) {
        register BlendKeyframe *branch_next asm("r0") = next;
        asm volatile ("" : "+r"(branch_next));
        if (branch_next == 0) {
            g_control_flags_03000940.bldalpha_lo = current->first;
            g_control_flags_03000940.bldalpha_hi = current->second;
        } else {
            register s32 raw_elapsed asm("r6");
            register s32 raw_duration asm("r5");
            register u32 raw_next_first asm("r1");
            register u32 raw_current_first asm("r2");
            s16 elapsed, duration, second_delta;
            u32 next_first, current_first;
            /* Captured input phase: original unsigned halfword observations,
             * two wrapping differences and two byte observations. Inputs are
             * real typed owners. The memory clobber conservatively models the
             * five hidden reads without extra address-only reload operands. */
            asm volatile (
                "mov r1, %4\n\t"
                "ldrh %0, [r1, #8]\n\t"
                "ldrh r0, [%5]\n\t"
                "sub %0, %0, r0\n\t"
                "mov r2, %6\n\t"
                "ldrh %1, [r2]\n\t"
                "sub %1, %1, r0\n\t"
                "ldrb %2, [r2, #2]\n\t"
                "ldrb %3, [%5, #2]"
                : "=&r"(raw_elapsed), "=&r"(raw_duration),
                  "=&r"(raw_next_first), "=&r"(raw_current_first)
                : "h"(blend), "r"(current), "h"(next)
                : "r0", "cc", "memory");
            elapsed = raw_elapsed;
            duration = raw_duration;
            next_first = raw_next_first;
            current_first = raw_current_first;
            second_delta = next->second - current->second;

            g_control_flags_03000940.bldalpha_lo =
                current_first + ((s32)next_first - (s32)current_first) * elapsed / duration;
            g_control_flags_03000940.bldalpha_hi =
                current->second + second_delta * elapsed / duration;
        }
    }
    {
        register BlendState *advance_base asm("r6") = blend;
        asm volatile ("" : "+r"(advance_base));
        advance_base->cursor++;
    }
    {
        register BlendKeyframe *final_next asm("r0") = next;
        asm volatile ("" : "+r"(final_next));
        if (final_next == 0)
            return 1;
        return 0;
    }
}
