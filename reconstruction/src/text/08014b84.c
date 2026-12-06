/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08014B84.c
 * Original SHA-256: cc4e54f6fdde1421bfcb9935db9ab8ac3cc3e651affab70757e65c1278e7101a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/unsigned_types.h"

enum {
    TEXT_CONTROL_PREFIX = 0x40,
    TEXT_CONTROL_COUNTED_STOP = 0x63,
    TEXT_CONTROL_STOP_N = 0x6E,
    TEXT_CONTROL_EXPAND_CALLBACK = 0x25,
    TEXT_CONTROL_OFFSET_LEFT = 0x3C,
    TEXT_CONTROL_OFFSET_RIGHT = 0x3E,
    TEXT_SHORT_TOKEN_BYTES = 2,
    TEXT_PARAMETER_TOKEN_BYTES = 3,
    TEXT_TWO_PARAMETER_TOKEN_BYTES = 4,
};


// Complete target [0x08014B84, 0x08014D42): 446 bytes, 223 instructions.
u8 * FindEncodedTextAfterCountedControl(u8 *text, u8 index) __asm__("func_08014B84");

u8 * FindEncodedTextAfterCountedControl(u8 *text, u8 index)
{
    u8 *p = text;
    u8 count = 0;

    if (index == 0)
        return text;
    while (*p) {
        if (*p != TEXT_CONTROL_PREFIX) {
            p += TEXT_SHORT_TOKEN_BYTES;
            continue;
        }
        switch (p[1]) {
        case 'a':
        case 'b':
        case 'k':
        case TEXT_CONTROL_STOP_N:
        case 'p':
        case 's':
        case 'u':
        case 'w':
        case 'x':
        case 'y':
            p += TEXT_SHORT_TOKEN_BYTES;
            break;
        case TEXT_CONTROL_COUNTED_STOP:
            p += TEXT_SHORT_TOKEN_BYTES;
            count++;
            if (count == index)
                return p;
            break;
        case '!':
        case TEXT_CONTROL_EXPAND_CALLBACK:
        case TEXT_CONTROL_OFFSET_LEFT:
        case TEXT_CONTROL_OFFSET_RIGHT:
        case 'g':
        case 'l':
        case 'r':
        case 't':
            p += TEXT_PARAMETER_TOKEN_BYTES;
            break;
        case 'f':
            p += TEXT_TWO_PARAMETER_TOKEN_BYTES;
            break;
        }
    }
    return 0;
}
