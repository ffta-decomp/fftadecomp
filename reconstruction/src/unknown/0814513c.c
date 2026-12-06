#include "ffta/types.h"

typedef struct {
    u8 reserved_00[11];
    u8 priority;
    u8 reserved_12[12];
    void *mix_buffer;
} AudioPlayer;

typedef struct AudioTrack AudioTrack;

typedef struct {
    AudioPlayer *player;
    AudioTrack *tracks;
    u8 track_count;
    u8 reserved_09;
    volatile u16 priority;
} AudioPlayerRecord;

extern const u8 AudioCodeThumbStart[];
extern u8 AudioCodeRam[];
extern u8 AudioSchedulerBuffer[];
extern u8 AudioDriverBuffer[];
extern const u8 DefaultAudioPlayerLimit[];
extern const AudioPlayerRecord DefaultAudioPlayers[];
extern u8 AudioMixBuffer[];

extern void CopyAudioBlock(const void *source, void *destination, u32 control);
extern void InitializeAudioScheduler(void *scheduler);
extern void InitializeAudioDriver(void *driver);
extern void SetAudioMode(u32 mode);
extern void InitializeAudioPlayer(AudioPlayer *player, AudioTrack *tracks, u8 track_count);

void InitializeAudioPlayers(void) asm("CoreLibrary42_0014513C");

void InitializeAudioPlayers(void)
{
    const AudioPlayerRecord *entry;
    u32 count;
    register u32 initial_count asm ("r0");

    CopyAudioBlock((const void *)((u32)AudioCodeThumbStart & ~1u), AudioCodeRam, 0x040000e0);
    InitializeAudioScheduler(AudioSchedulerBuffer);
    InitializeAudioDriver(AudioDriverBuffer);
    SetAudioMode(0x0095f800);

    initial_count = (u16)(u32)DefaultAudioPlayerLimit;
    asm ("" : "+r" (initial_count));
    if (initial_count == 0)
        return;
    entry = DefaultAudioPlayers;
    asm ("" : "+r" (entry));
    count = initial_count;
    do {
        AudioPlayer *player = entry->player;

        InitializeAudioPlayer(player, entry->tracks, entry->track_count);
        player->priority = entry->priority;
        player->mix_buffer = AudioMixBuffer;
        entry++;
        count--;
    } while (count != 0);
}
