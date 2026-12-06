/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D7150.c
 * Original SHA-256: 4519946d38c76c95f6481b46531691c9f325c9d29c0f3143ce7591395a72ed15
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// 0x080D7150..0x080D71A8: 88 bytes, 44 instructions.
void func_080D7150(const u8 *source, u16 count, u8 *destination, u8 palette)
{
    u8 high_palette = palette << 4;
    u16 i;

    for (i = 0; i < count; i++) {
        u32 bits = source[i];
        u16 pixel;

        for (pixel = 0; pixel < 2; pixel++) {
            *destination = bits & 0xF;
            if (*destination) {
                *destination |= high_palette;
            }
            destination++;
            bits >>= 4;
        }
    }
}
