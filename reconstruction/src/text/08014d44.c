/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08014D44.c
 * Original SHA-256: bda7c7eb571e510cf74517fcfd27aa8c2992183154693f12ad6dc1fb47303056
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* Target 0x08014D44..0x08014F10: complete 460-byte body. */
#include "ffta/unsigned_types.h"

enum {
    TEXT_CONTROL_PREFIX = 0x40,
    TEXT_CONTROL_COUNTED_STOP = 0x63,
    TEXT_CONTROL_STOP_N = 0x6E,
    TEXT_CONTROL_EXPAND_CALLBACK = 0x25,
    TEXT_CONTROL_OFFSET_LEFT = 0x3C,
    TEXT_CONTROL_OFFSET_RIGHT = 0x3E,
    TEXT_CONTROL_STRING_PAIR = 0x53,
    TEXT_SHORT_TOKEN_BYTES = 2,
    TEXT_PARAMETER_TOKEN_BYTES = 3,
    TEXT_TWO_PARAMETER_TOKEN_BYTES = 4,
};


u16 CountMatchingTextMarkerOpcodes(const u8 *input, u8 code) __asm__("func_08014D44");

u16 CountMatchingTextMarkerOpcodes(const u8 *input, u8 code)
{
    const u8 *text = input;
    u16 count = 0;
    while (*text) {
        if (*text != TEXT_CONTROL_PREFIX) {
            text += TEXT_SHORT_TOKEN_BYTES;
        } else {
            if (text[1] == code)
                count++;
            switch (text[1]) {
            case 'a':
            case 'b':
            case TEXT_CONTROL_COUNTED_STOP:
            case 'k':
            case TEXT_CONTROL_STOP_N:
            case 'p':
            case 's':
            case 'u':
            case 'w':
            case 'x':
            case 'y':
                text += TEXT_SHORT_TOKEN_BYTES;
                break;
            case '!':
            case TEXT_CONTROL_EXPAND_CALLBACK:
            case TEXT_CONTROL_OFFSET_LEFT:
            case TEXT_CONTROL_OFFSET_RIGHT:
            case 'g':
            case 'l':
            case 'r':
            case 't':
                text += TEXT_PARAMETER_TOKEN_BYTES;
                break;
            case 'f':
                text += TEXT_TWO_PARAMETER_TOKEN_BYTES;
                break;
            case TEXT_CONTROL_STRING_PAIR:
                {
                int i;
                for (i = 0; i < 2; i++)
                    while (*text++);
            }
                break;
            }
        }
    }
    return count;
}
