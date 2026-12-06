/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08014F10.c
 * Original SHA-256: 8e8304ee4612a6e6a9f4a7e838d49b57c8790abb857f33353218733055fd1a23
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Target: 0x08014F10-0x080150D2, 450 complete bytes (jump table at 0x08014F44).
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


u8 * FindTextMarkerByOpcode(u8 *text, u8 opcode) __asm__("func_08014F10");

u8 * FindTextMarkerByOpcode(u8 *text, u8 opcode)
{
    u8 *cursor = text;
    int string_index;

    while (*cursor != 0) {
        if (*cursor != TEXT_CONTROL_PREFIX) {
            cursor += TEXT_SHORT_TOKEN_BYTES;
            continue;
        }
        if (cursor[1] == opcode) {
            return cursor;
        }
        switch (cursor[1]) {
        case '!':
        case TEXT_CONTROL_EXPAND_CALLBACK:
        case TEXT_CONTROL_OFFSET_LEFT:
        case TEXT_CONTROL_OFFSET_RIGHT:
        case 'g':
        case 'l':
        case 'r':
        case 't':
            cursor += TEXT_PARAMETER_TOKEN_BYTES;
            break;
        case 'f':
            cursor += TEXT_TWO_PARAMETER_TOKEN_BYTES;
            break;
        case TEXT_CONTROL_STRING_PAIR:
            for (string_index = 0; string_index < 2; string_index++) {
                while (*cursor++ != 0)
                    continue;
            }
            break;
        case 'a':
        case 'b':
        case 'k':
        case TEXT_CONTROL_STOP_N:
        case 'p':
        case 's':
        case 'u':
        case 'w':
        case 'x':
            cursor += TEXT_SHORT_TOKEN_BYTES;
            break;
        case TEXT_CONTROL_COUNTED_STOP:
            return 0;
        }
    }
    return 0;
}
