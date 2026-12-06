#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08146554.c; original SHA256 50e369c0acdc1e89c74498f28d4147114e9f67fe8652c9e043e98ca360a26515; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x2C];
    u8 attack;
    u8 unknown_2D[0x13];
    const u8 *cursor;
} MusicTrack;

/* Complete target: [0x08146554, 0x08146566), 18 bytes.
 * MusicPlayer2000 MP2K_event_xatta, from SAT-R/sa2 src/lib/m4a/m4a.c.
 * Read the command byte into the track's attack and advance. */
void func_08146554(void *player, MusicTrack *track)
{
    track->attack = *track->cursor;
    track->cursor++;
}
