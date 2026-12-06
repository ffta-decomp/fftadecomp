#include "ffta/types.h"

typedef struct {
    u8 reserved[64];
    const u8 *cursor;
} AudioCursor;

/* Native helper ABI: source in R2, byte result in R3; R0/R1/R2 preserved.
 * It validates the real source address and reads its byte. */
extern void func_08144944(void);

__attribute__((naked))
void ReadEncodedAudioCursor(void *unused, AudioCursor *incoming)
{
    register AudioCursor *state asm("r1") = incoming;
    register const u8 *source asm("r2");
    register u32 encoded asm("r0");
    register u32 low asm("r3");

    /* Original frame: one real incoming LR save, no C stack objects/spills. */
    asm volatile ("push {lr}" : : : "memory");
    source = state->cursor;
    encoded = source[3];

    encoded = (encoded << 8) | source[2];
    encoded = (encoded << 8) | source[1];
    encoded <<= 8;

    /* Four-byte real call island; C performs all word construction/stores. */
    asm volatile ("bl func_08144944"
                  : "=r" (low), "+r" (encoded), "+r" (state)
                  : "r" (source)
                  : "lr", "cc", "memory");
    state->cursor = (const u8 *)(encoded | low);
    /* Restore the actual incoming return address saved at entry. */
    asm volatile ("pop {r0}\n\tbx r0" : : : "r0", "memory");
}
