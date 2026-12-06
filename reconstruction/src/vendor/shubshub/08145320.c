#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08145320.c; original SHA256 bdc4809760ce1bed571d95c214138a62d960ff92da00d233ee9b6b650e71c500; original notices retained; no additional license grant. */

typedef struct MusicPlayer MusicPlayer;
extern void func_08145100(MusicPlayer *player);

/* Complete target: [0x08145320, 0x0814532A), 10 bytes.
 * MusicPlayer2000 m4aMPlayContinue, from SAT-R/sa2 src/lib/m4a/m4a.c. */
void func_08145320(MusicPlayer *player)
{
    func_08145100(player);
}
