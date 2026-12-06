#include "ffta/types.h"

typedef struct {
    u8 flags;
    u8 unknown_01[23];
    u8 mode;
    u8 unknown_19[39];
    const u8 *command;
} AudioTrack;
extern void ReadAudioCommandParameter(void);

/* Original24B actual IP/call/return ABI8B; mode compare/update and flags are C.
 * R0 contains the old mode on every original return path. */
__attribute__((naked))
u32 UpdateAudioCommandMode(void *unused, AudioTrack *incoming)
{
    register AudioTrack *track asm("r1") = incoming;
    register u32 value asm("r3");
    register u32 flags asm("r3");
    register u32 mode asm("r0");
    register u32 return_address asm("r12");

    asm volatile ("mov %0, lr\n\tbl ReadAudioCommandParameter"
                  : "=&r" (return_address), "=r" (value), "+r" (track)
                  : : "r2", "lr", "cc", "memory");
    mode = track->mode;
    if (mode != value) {
        track->mode = value;
        flags = track->flags;
        flags |= 15;
        asm ("" : "+r" (flags));
        track->flags = flags;
    }
    asm volatile ("bx %0" : : "r" (return_address), "r" (mode) : "memory");
    return mode;
}
