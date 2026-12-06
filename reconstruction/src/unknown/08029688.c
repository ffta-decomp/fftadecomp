/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08029688.c
 * Original SHA-256: be4c306cf8b14b968fdce807bcc957a2f58ecd3f431b4ff778efc172fcf8547d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 *tiles;
} DecimalTileWindow;

void func_08029688(DecimalTileWindow *window, u8 x, u8 y, u8 width,
                   u32 number, u8 palette)
{
    u8 i;

    for (i = 0; i < width; i++) {
        window->tiles[y * 32 + x + (width - i)] =
            (number % 10 + 30) | (palette << 12);
        number /= 10;
        if (number == 0) {
            for (i++; i < width; i++)
                window->tiles[y * 32 + x + (width - i)] = 0;
            break;
        }
    }
}
