/* Source-informed MP2K FadeOutBody adaptation; see ../vendor-provenance.json. */
#include "ffta/types.h"

typedef struct {
    u8 flags;
    u8 unknown01[18];
    u8 fade_volume;
    u8 unknown14[60];
} FadingAudioTrack;
typedef struct {
    u8 unknown00[4];
    u32 status;
    u8 track_count;
    u8 unknown09[27];
    u16 fade_interval;
    u16 fade_counter;
    u16 fade_volume;
    u16 unknown2a;
    FadingAudioTrack *tracks;
} FadingAudioPlayer;
typedef char FadeTrackStride[(sizeof(FadingAudioTrack)==80)?1:-1];
typedef char FadePlayerPrefix[(sizeof(FadingAudioPlayer)==48)?1:-1];
extern void StopFadingAudioTrack(FadingAudioPlayer *, FadingAudioTrack *);
void UpdateAudioPlayerFade(FadingAudioPlayer *) asm("CoreLibrary42_001459D0");

void UpdateAudioPlayerFade(FadingAudioPlayer *player)
{
    s32 remaining;
    FadingAudioTrack *track;
    u16 volume;

    if (player->fade_interval == 0)
        return;
    if (--player->fade_counter != 0)
        return;
    player->fade_counter = player->fade_interval;
    if (player->fade_volume & 2) {
        if ((u16)(player->fade_volume += 16) >= 256) {
            player->fade_volume = 256;
            player->fade_interval = 0;
        }
    } else {
        if ((s16)(player->fade_volume -= 16) <= 0) {
            remaining = player->track_count;
            track = player->tracks;
            while (remaining > 0) {
                u32 temporary;
                StopFadingAudioTrack(player, track);
                /* Native 08145A32..38: R7 is scratch inside this real read,
                 * not a C fixed-frame-pointer local. Masked zero is the byte OUT. */
                __asm__ volatile("mov %0, #1\n\tldrh r7, %1\n\tand %0, r7"
                    : "=l"(temporary) : "m"(player->fade_volume) : "r7", "cc");
                if (!temporary)
                    track->flags = temporary;
                remaining--;
                track++;
            }
            {
                u32 masked;
                /* Original post-loop MOV/LDRH/destructive AND; R1 is real scratch. */
                __asm__ volatile("mov %0, #1\n\tldrh r1, %1\n\tand %0, r1"
                    : "=l"(masked) : "m"(player->fade_volume) : "r1", "cc");
            if (masked)
                player->status |= 0x80000000;
            else
                player->status = 0x80000000;
            }
            player->fade_interval = 0;
            return;
        }
    }
    remaining = player->track_count;
    track = player->tracks;
    while (remaining > 0) {
        if (track->flags & 0x80) {
            u32 scaled_volume;
            /* Native 08145A7E..82, precise halfword input and real scaled output. */
            __asm__("ldrh r7, %1\n\tlsr %0, r7, #2"
                : "=l"(scaled_volume) : "m"(player->fade_volume) : "r7", "cc");
            track->fade_volume = scaled_volume;
            track->flags |= 3;
        }
        remaining--;
        track++;
    }
}
