/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080149C0.c
 * Original SHA-256: 5e2caf7e48b67aea1fffb8bd4c4971f31a76827dcd1b5c5a9b447a7bec6bcdca
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Target 0x080149C0..0x08014B84: complete 452-byte body (jump table inline).
#include "ffta/unsigned_types.h"

enum {
    TEXT_CONTROL_PREFIX = 0x40,
    TEXT_CONTROL_COUNTED_STOP = 0x63,
    TEXT_CONTROL_STOP_N = 0x6E,
    TEXT_CONTROL_EXPAND_CALLBACK = 0x25,
    TEXT_SHORT_TOKEN_BYTES = 2,
    TEXT_PARAMETER_TOKEN_BYTES = 3,
    TEXT_TWO_PARAMETER_TOKEN_BYTES = 4,
};


u16 CountEncodedTextBytes(const u8 *input) __asm__("func_080149C0");

u16 CountEncodedTextBytes(const u8 *input)
{
    const u8 *text = input;
    int done = 0;
    u16 count = 0;
    /* Unknown controls retain the original same-byte redispatch. */
    while (!done && *text) {
        if (*text != TEXT_CONTROL_PREFIX) {
            count += TEXT_SHORT_TOKEN_BYTES;
            text += TEXT_SHORT_TOKEN_BYTES;
        } else {
            switch (text[1]) {
            case TEXT_CONTROL_COUNTED_STOP:
            case TEXT_CONTROL_STOP_N:
                count += TEXT_SHORT_TOKEN_BYTES;
                done = 1;
                break;
            case 'a':
            case 'b':
            case 'k':
            case 'p':
            case 's':
            case 'u':
            case 'w':
            case 'x':
            case 'y':
                count += TEXT_SHORT_TOKEN_BYTES;
                text += TEXT_SHORT_TOKEN_BYTES;
                break;
            case '!':
            case TEXT_CONTROL_EXPAND_CALLBACK:
            case 'g':
            case 'l':
            case 'r':
            case 't':
                count += TEXT_PARAMETER_TOKEN_BYTES;
                text += TEXT_PARAMETER_TOKEN_BYTES;
                break;
            case 'f':
                count += TEXT_TWO_PARAMETER_TOKEN_BYTES;
                text += TEXT_TWO_PARAMETER_TOKEN_BYTES;
                break;
            }
        }
    }
    return count;
}
