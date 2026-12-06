/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08002950.c
 * Original SHA-256: 785fe9ba2ab6748e5e11ab36c63a465514db1bf88cbd9dbfe220d12cca87f3d5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete target [0x08002950, 0x080029CC): 124 bytes. */
s16 func_08002950(const u16 *text)
{
    s16 negative = 0;
    s16 value = 0;
    const u16 digit_bias = -'0';

    while ((u8)*text == '\t' || *text == ' ')
        text++;
    if ((*text & 0xFF) == '-') {
        negative = 1;
        text++;
    }
    while ((u16)((*text & 0xFF) - '0') <= 9) {
        value = value * 10 + ((*text & 0xFF) + digit_bias);
        text++;
    }
    if (negative)
        return -value;
    return value;
}
