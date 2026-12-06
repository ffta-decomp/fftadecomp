#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/081464E4.c; original SHA256 7ebfdc0adfcfcda3d471a24bb42adeb0bebedb1d97331c40e58d384d123fa5a7; original notices retained; no additional license grant. */

typedef struct MusicPlayer MusicPlayer;
typedef struct MusicTrack MusicTrack;
typedef void (*CommandHandler)(MusicPlayer *, MusicTrack *);
extern CommandHandler data_02008E60[];

/* Complete target: [0x081464E4, 0x081464F8), 20 bytes.
 * MusicPlayer2000 MP2K_event_xxx, from SAT-R/sa2 src/lib/m4a/m4a.c.
 * Dispatch the extension command through jump-table entry zero. */
void func_081464E4(MusicPlayer *player, MusicTrack *track)
{
    CommandHandler handler = data_02008E60[0];

    handler(player, track);
}
