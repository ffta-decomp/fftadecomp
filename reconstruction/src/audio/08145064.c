#include "ffta/types.h"

typedef struct {
    u8 unknown_00[64];
    const u8 *command;
} AudioTrack;

/* Original10B customreturn ABI: actualbyte in R3, R0/R1 preserved.
 * Callers08145070/08145084 immediately store/compare that R3 result.
 * Pointer advance and byte read are C; only actual BXLR is mixed2B. */
__attribute__((naked))
void ReadRawAudioCommand(void *incoming_context, AudioTrack *incoming)
{
    register void *context asm("r0") = incoming_context;
    register AudioTrack *track asm("r1") = incoming;
    register const u8 *cursor asm("r2");
    register u32 value asm("r3");
    const u8 *next;

    cursor = track->command;
    next = cursor + 1;
    track->command = next;
    value = *cursor;
    asm volatile ("bx lr"
                  : : "r" (value), "r" (context), "r" (track), "r" (cursor)
                  : "memory");
}
