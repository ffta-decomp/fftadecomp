#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080142DC.c; SHA256 6e39f22cce8199dadb9995f13602c0c40c4ccbe2af6f126b90332800a475b8cc; original notices retained. */
#include "text/number_text.h"

extern void FormatUnsignedDecimalAscii6(s16 value, u8 *text) __asm__("func_08002FB8");
extern u32 ReadNulTerminatedByteLength(const void *text) __asm__("func_081444B8");

enum {
    NUMBER_ZERO_GLYPH_HIGH = 0x81,
    NUMBER_ZERO_GLYPH_LOW = 0x18,
    NUMBER_ASCII_GLYPH_OFFSET = 0xE8,
    NUMBER_GLYPH_HIGH_BIT = 0x8000
};

/* Number and width retain their U16/U8 truncations. The U16 return includes
 * the NUL byte, unlike WriteUnsignedNumberText. */
u16 WriteZeroPaddedHalfwordNumberText(void *destination, u32 number, u32 field_width)
{
    u16 value = number;
    u8 width = field_width;
    u8 text[8];
    u8 *digits;
    u8 *out;
    s32 length;
    s32 remaining;
    s32 i;
    s32 digit;
    u16 written;
    u16 glyph;

    if (width == 0)
        width = 1;
    FormatUnsignedDecimalAscii6(value, text);
    digits = text;
    length = ReadNulTerminatedByteLength(text);
    remaining = 0;
    for (i = 0; i < length; i++, digits++) {
        if (*digits != ' ') {
            remaining = length - i;
            break;
        }
    }
    out = destination;
    written = 0;
    digit = 0;
    for (i = 0; i < width; i++) {
        if (width > remaining) {
            *out++ = NUMBER_ZERO_GLYPH_HIGH;
            *out++ = NUMBER_ZERO_GLYPH_LOW;
            written += 2;
            remaining++;
        } else {
            glyph = (digits[digit] + NUMBER_ASCII_GLYPH_OFFSET) | (s16)NUMBER_GLYPH_HIGH_BIT;
            digit++;
            *out++ = glyph >> 8;
            *out++ = glyph;
            written += 2;
        }
    }
    *out = 0;
    written++;
    return written;
}
