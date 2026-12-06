#include "ffta/types.h"

typedef struct {
    u8 unknown_00[64];
    const u8 *command;
} AudioTrack;

/* Interior entry08144962 consumes advanced R2, advances track->command,
 * validates/returns the next byte in R3; R0/R1/R2/IP are preserved. */
extern void ReadAdvancedAudioParameter(void);
#define SOUND_REGISTER_BASE ((volatile u8 *)0x04000060)

/* Original24B: source and MMIO operations are C; real custom ABI islands8B. */
__attribute__((naked))
void WriteAudioSoundRegister(void *unused, AudioTrack *incoming)
{
    register AudioTrack *track asm("r1") = incoming;
    register const u8 *cursor asm("r2");
    register u32 value asm("r3");
    register volatile u8 *destination asm("r0");
    register u32 return_address asm("r12");

    asm volatile ("mov %0, lr" : "=r" (return_address));
    cursor = track->command;
    value = *cursor++;
    /* NativeR0 first carries the hardware base, then its indexed address. */
    destination = SOUND_REGISTER_BASE;
    asm ("" : "+r" (destination));
    destination += value;
    asm volatile ("bl ReadAdvancedAudioParameter"
                  : "=r" (value), "+r" (destination)
                  : "r" (track), "r" (cursor)
                  : "lr", "cc", "memory");
    *destination = value;
    asm volatile ("bx %0" : : "r" (return_address) : "memory");
}
