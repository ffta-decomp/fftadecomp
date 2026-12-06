/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019398.c
 * Original SHA-256: ce214ed9a597cb1295b27dc280aec43c7b4d5e2f5029b685902276272d0d749f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "text/number_text.h"

extern u8 IndexedTextBytePairs[][2] __asm__("data_0200216A");
extern u16 WriteNumericWidthPrefix(u8 *destination, s8 width)
    __asm__("func_08018CB8");
extern u16 WriteUnsignedNumberText(u8 *destination, u32 value)
    __asm__("func_08018ABC");

/* The byte owner is unresolved; keep the reload after the width callback. */
enum { SINGLE_DIGIT_WIDTH_PREFIX = 8 };

/* Complete [0x08019398, 0x080193CC): 52 bytes, 22 instructions. */
u32 WriteIndexedByteNumberText(u8 *destination, u8 index)
{
    u8 *cursor = destination;
    u8 *entry = IndexedTextBytePairs[index];

    if (entry[0] < 10)
        cursor += WriteNumericWidthPrefix(cursor, SINGLE_DIGIT_WIDTH_PREFIX);
    WriteUnsignedNumberText(cursor, entry[0]);

    return 0;
}
