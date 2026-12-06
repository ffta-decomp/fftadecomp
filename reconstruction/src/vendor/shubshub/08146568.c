#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08146568.c; original SHA256 63192674f4c3bb4955d8a329d72eb06b9d2b6219ea5673d765fc1a067f24f54d; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x2D];
    u8 decay;
    u8 unknown_2E[0x12];
    const u8 *cursor;
} MusicTrack;

/* Complete target: [0x08146568, 0x0814657A), 18 bytes.
 * MusicPlayer2000 MP2K_event_xdeca, from SAT-R/sa2 src/lib/m4a/m4a.c.
 * Read the command byte into the track's decay and advance. */
void func_08146568(void *player, MusicTrack *track)
{
    track->decay = *track->cursor;
    track->cursor++;
}
