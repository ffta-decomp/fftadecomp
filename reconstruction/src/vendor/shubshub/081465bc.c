#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/081465BC.c; original SHA256 cedec57dc66d8f2aba9111a164d449f76764cd63777106013c3b84f19bb8cccb; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x26];
    u8 length;
    u8 unknown_27[0x19];
    const u8 *cursor;
} MusicTrack;

/* Complete target: [0x081465BC, 0x081465CE), 18 bytes.
 * MusicPlayer2000 MP2K_event_xleng, from SAT-R/sa2 src/lib/m4a/m4a.c.
 * Read the command byte into the track's length and advance. */
void func_081465BC(void *player, MusicTrack *track)
{
    track->length = *track->cursor;
    track->cursor++;
}
