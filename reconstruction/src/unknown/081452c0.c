#include "ffta/types.h"

typedef struct {
    const void *resource;
} ActiveAudioPlayer;

typedef struct {
    ActiveAudioPlayer *player;
    u32 reserved[2];
} AudioPlayerRecord;

typedef struct {
    const void *resource;
    u16 player_index;
    u16 reserved_06;
} AudioResourceRecord;

extern const AudioPlayerRecord DefaultAudioPlayers[];
extern const AudioResourceRecord AudioResourceRecords[];
extern void ContinueAudioPlayer(ActiveAudioPlayer *player);

void ContinueMatchingAudioPlayer(u16 resource_index)
    asm("CoreLibrary42_001452C0");

void ContinueMatchingAudioPlayer(u16 resource_index)
{
    register u32 aligned_index asm ("r0") = (u32)resource_index << 16;
    register const AudioPlayerRecord *players asm ("r2");
    register const AudioResourceRecord *resources asm ("r1");
    register const AudioResourceRecord *record asm ("r0");
    register ActiveAudioPlayer *player asm ("r2");

    asm ("" : "+r" (aligned_index));
    players = DefaultAudioPlayers;
    asm ("" : "+r" (players));
    resources = AudioResourceRecords;
    asm ("" : "+r" (resources));
    record = (const AudioResourceRecord *)((aligned_index >> 13) + (u32)resources);
    asm ("" : "+r" (record));
    player = players[record->player_index].player;
    asm ("" : "+r" (player));

    if (player->resource == record->resource)
        ContinueAudioPlayer(player);
}
