#include "ffta/types.h"
typedef struct {
    u8 unknown_00[3];
    u8 repetitions;
    u8 unknown_04[60];
    const u8 *command;
} AudioTrack;
extern void ReadAudioCommandParameter(void);
extern void ContinueAudioCommandSharedFrame(void);
/* This inline exit never returns to its C call site: it branches to the
 * original shared body, which consumes the enclosing wrapper's saved LR. */
static __inline__ __attribute__((noreturn))
void ExitThroughAudioSharedFrame(void *incoming_context, AudioTrack *incoming_track,
                                const u8 *incoming_cursor)
{
    register void *context asm("r0") = incoming_context;
    register AudioTrack *track asm("r1") = incoming_track;
    register const u8 *cursor asm("r2") = incoming_cursor;
    asm volatile ("b ContinueAudioCommandSharedFrame"
                  : : "r"(context), "r"(track), "r"(cursor) : "memory");
}

/* Original single-LR frame. Terminal branches reuse its shared POP/BX return.
 * Every memory access and counter operation below is C. */
__attribute__((naked))
void AudioDispatchSharedFrameWrapper(void *incoming_context, AudioTrack *incoming)
{
    register void *context asm("r0") = incoming_context;
    register AudioTrack *track asm("r1") = incoming;
    register const u8 *cursor asm("r2");
    register u32 value asm("r3");
    register u32 count asm("r12");
    asm volatile ("push {lr}" : : "r"(context), "r"(track) : "memory");
    cursor = track->command;
    value = *cursor;
    if (value == 0) {
        cursor++;
        track->command = cursor;
        ExitThroughAudioSharedFrame(context, track, cursor);
    }
    value = track->repetitions;
    value++;
    track->repetitions = value;
    count = value;
    asm volatile ("bl ReadAudioCommandParameter"
                  : "=r"(value), "=r"(cursor), "+r"(track)
                  : "r"(count), "r"(context) : "lr", "cc", "memory");
    if (count < value) {
        ExitThroughAudioSharedFrame(context, track, cursor);
    }
    value = 0;
    track->repetitions = value;
    cursor += 5;
    track->command = cursor;
    asm volatile ("pop {r0}\n\tbx r0" : : : "r0", "memory");
}
