#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/081465A4.c; original SHA256 01497aae00b463ce48ab6b00463e81f25a12f0e8e1883e2a0cd5f6345e5e1a75; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x1E];
    u8 echo_volume;
    u8 unknown_1F[0x21];
    const u8 *cursor;
} MusicTrack;

/* Complete target: [0x081465A4, 0x081465B0), 12 bytes.
 * MusicPlayer2000 MP2K_event_xiecv, from SAT-R/sa2 src/lib/m4a/m4a.c.
 * Read the command byte into the track's echo volume and advance. */
void func_081465A4(void *player, MusicTrack *track)
{
    track->echo_volume = *track->cursor;
    track->cursor++;
}
