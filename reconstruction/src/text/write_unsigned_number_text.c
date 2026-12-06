/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018ABC.c
 * Original SHA-256: f9aff16f1bc3adcf0579128568495678d8740f27351f938b1fcc418bca87dfc1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

enum { ENCODED_ZERO_GLYPH_CODE = 0x8118 };

/* Complete target: [0x08018ABC, 0x08018C24), 360 bytes. */
u16 WriteUnsignedNumberText(u8 *destination, u32 remaining_value) __asm__("func_08018ABC");

u16 WriteUnsignedNumberText(u8 *destination, u32 remaining_value)
{
    u16 zero_glyph_code = ENCODED_ZERO_GLYPH_CODE;
    u8 *cursor = destination;
    u8 has_leading_digit = 0;
    u16 digit_or_glyph_code = 0;

    while (remaining_value >= 1000000) {
        remaining_value -= 1000000;
        digit_or_glyph_code++;
        has_leading_digit = 1;
    }
    if (digit_or_glyph_code != 0) {
        digit_or_glyph_code += zero_glyph_code;
        *cursor++ = digit_or_glyph_code >> 8;
        *cursor++ = digit_or_glyph_code;
    }

    digit_or_glyph_code = 0;
    while (remaining_value >= 100000) {
        remaining_value -= 100000;
        digit_or_glyph_code++;
        has_leading_digit = 1;
    }
    if (digit_or_glyph_code != 0 || has_leading_digit) {
        digit_or_glyph_code += zero_glyph_code;
        *cursor++ = digit_or_glyph_code >> 8;
        *cursor++ = digit_or_glyph_code;
    }

    digit_or_glyph_code = 0;
    while (remaining_value >= 10000) {
        remaining_value -= 10000;
        digit_or_glyph_code++;
        has_leading_digit = 1;
    }
    if (digit_or_glyph_code != 0 || has_leading_digit) {
        digit_or_glyph_code += zero_glyph_code;
        *cursor++ = digit_or_glyph_code >> 8;
        *cursor++ = digit_or_glyph_code;
    }

    digit_or_glyph_code = 0;
    while (remaining_value >= 1000) {
        remaining_value -= 1000;
        digit_or_glyph_code++;
        has_leading_digit = 1;
    }
    if (digit_or_glyph_code != 0 || has_leading_digit) {
        digit_or_glyph_code += zero_glyph_code;
        *cursor++ = digit_or_glyph_code >> 8;
        *cursor++ = digit_or_glyph_code;
    }

    digit_or_glyph_code = 0;
    while (remaining_value >= 100) {
        remaining_value -= 100;
        digit_or_glyph_code++;
        has_leading_digit = 1;
    }
    if (digit_or_glyph_code != 0 || has_leading_digit) {
        digit_or_glyph_code += zero_glyph_code;
        *cursor++ = digit_or_glyph_code >> 8;
        *cursor++ = digit_or_glyph_code;
    }

    digit_or_glyph_code = 0;
    while (remaining_value >= 10) {
        remaining_value -= 10;
        digit_or_glyph_code++;
        has_leading_digit = 1;
    }
    if (digit_or_glyph_code != 0 || has_leading_digit) {
        digit_or_glyph_code += zero_glyph_code;
        *cursor++ = digit_or_glyph_code >> 8;
        *cursor++ = digit_or_glyph_code;
    }

    digit_or_glyph_code = remaining_value;
    digit_or_glyph_code += zero_glyph_code;
    *cursor++ = digit_or_glyph_code >> 8;
    *cursor++ = digit_or_glyph_code;
    *cursor = 0;
    return cursor - destination;
}
