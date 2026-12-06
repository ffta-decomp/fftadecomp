/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080894AC.c
 * Original SHA-256: e50233f272922850941e6e87cdf74278c9bca73a99c716b8a9104e4f7e927b27
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x18];
    u16 *first;
    u16 *second;
    u8 unknown_20[0x2C];
} TileBuffers080894AC;

extern TileBuffers080894AC data_030009E0[];

/* Complete [0x080894AC, 0x0808953E): 146 bytes, 63 instructions. */
void func_080894AC(s32 index, s32 second, s32 count)
{
    u16 *dest;
    s32 i;

    if (second == 0)
        dest = data_030009E0[index].first;
    else
        dest = data_030009E0[index].second;
    for (i = 0; i < (count << 10); i++) {
        u16 tile;

        if (i & 2) {
            tile = (i & 1) ? 0xa43c : 0xa43d;
            tile |= (i & 0x20) ? 0x800 : 0;
        } else {
            tile = (i & 1) ? 0xa03d : 0xa03c;
            tile |= (i & 0x20) ? 0x800 : 0;
        }
        *dest++ = tile;
    }
}
