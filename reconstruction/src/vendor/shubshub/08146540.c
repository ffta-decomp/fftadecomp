#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08146540.c; original SHA256 f989ee4f5a5679abfe0585eee4c4816494d68787a9a41f44b30af47f67d76d70; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x24];
    u8 tone_type;
    u8 unknown_25[0x1B];
    const u8 *cursor;
} MusicTrack;

/* Complete target: [0x08146540, 0x08146552), 18 bytes.
 * MusicPlayer2000 MP2K_event_xtype, from SAT-R/sa2 src/lib/m4a/m4a.c.
 * Read the command byte into the track's tone type and advance. */
void func_08146540(void *player, MusicTrack *track)
{
    track->tone_type = *track->cursor;
    track->cursor++;
}
