#include "ffta/types.h"

typedef struct {
    u8 flags;
    u8 unknown_01[11];
    u8 field_0C;
    u8 unknown_0D[51];
    const u8 *command;
} AudioTrack;
extern void ReadAudioCommandParameter(void);

/* Complete20B; real customABI8B, ordinaryCparameteradjust/store/flags12B.
 * Original R0context is preserved on return. */
__attribute__((naked))
void *StoreAudioCommandField0C(void *incoming_context, AudioTrack *incoming)
{
    register void *context asm("r0") = incoming_context;
    register AudioTrack *track asm("r1") = incoming;
    register u32 value asm("r3");
    register u32 flags asm("r3");
    register u32 return_address asm("r12");

    asm volatile ("mov %0, lr\n\tbl ReadAudioCommandParameter"
                  : "=&r" (return_address), "=r" (value), "+r" (track), "+r" (context)
                  : : "r2", "lr", "cc", "memory");
    value -= 64;
    asm ("" : "+r" (value));
    track->field_0C = value;
    flags = track->flags;
    flags |= 12;
    asm ("" : "+r" (flags));
    track->flags = flags;
    asm volatile ("bx %0" : : "r" (return_address), "r" (context) : "memory");
    return context;
}
