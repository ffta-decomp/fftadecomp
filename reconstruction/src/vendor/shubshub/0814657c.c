#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0814657C.c; original SHA256 a6e141d1cad4d3358dca35bdb3d83603d027a1397ae15990be6a7bb9587b9472; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x2E];
    u8 sustain;
    u8 unknown_2F[0x11];
    const u8 *cursor;
} MusicTrack;

/* Complete target: [0x0814657C, 0x0814658E), 18 bytes.
 * MusicPlayer2000 MP2K_event_xsust, from SAT-R/sa2 src/lib/m4a/m4a.c.
 * Read the command byte into the track's sustain and advance. */
void func_0814657C(void *player, MusicTrack *track)
{
    track->sustain = *track->cursor;
    track->cursor++;
}
