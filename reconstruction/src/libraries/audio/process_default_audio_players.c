#include "ffta/types.h"

typedef struct AudioPlayer AudioPlayer;

typedef struct {
    AudioPlayer *player;
    u32 reserved[2];
} DefaultAudioPlayerEntry;

/* This linker symbol is the table's numeric count, without storage. */
extern const u8 DefaultAudioPlayerLimit[];
extern const DefaultAudioPlayerEntry DefaultAudioPlayers[];
extern void StopAudioPlayer(AudioPlayer *player);

void StopDefaultAudioPlayers(void) asm("CoreFrontier_001452F4");

void StopDefaultAudioPlayers(void)
{
    register u32 initial_count asm ("r0") = (u16)(u32)DefaultAudioPlayerLimit;
    u32 count;
    const DefaultAudioPlayerEntry *entry;

    asm ("" : "+r" (initial_count));
    if (initial_count == 0)
        return;

    entry = DefaultAudioPlayers;
    asm ("" : "+r" (entry));
    count = initial_count;
    do {
        StopAudioPlayer(entry->player);
        entry++;
        count--;
    } while (count != 0);
}
