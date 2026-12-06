#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/080150D4.c; original notices retained; no additional license grant. */

/* 080150D4..0801510E: 58 bytes. */
u8 func_080150D4(const u8 *text)
{
    if (text[0] == '@') {
        switch (text[1]) {
        case '!':
        case '%':
        case 'g':
        case 'l':
        case 'r':
        case 't':
            return text[2];
        }
    }
    return 0xFF;
}
