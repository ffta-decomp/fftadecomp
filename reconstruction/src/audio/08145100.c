#include "ffta/types.h"

typedef struct {
    u8 reserved_00[4];
    u32 status;
    u8 reserved_08[44];
    u32 tag;
} AudioPlayer;

/* Original leaf never writes SP or LR. Only the real BXLR is mixed (2B). */
__attribute__((naked))
void ClearAudioStatePauseFlag(AudioPlayer *player)
{
    register u32 tag asm("r3") = player->tag;

    asm ("" : "+r" (tag));
    if (tag == 0x68736d53)
        player->status &= 0x7fffffffu;
    asm volatile ("bx lr" : : : "memory");
}
