/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080193CC.c
 * Original SHA-256: 12647408fabcab3716087d3969f6f42ca7d036492c862003ddfd5a56611e02e6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "text/number_text.h"

typedef struct {
    u8 unknown_00;
    u8 value;
} StoredTextByteView;

extern StoredTextByteView StoredTextByte __asm__("data_020021B4");
extern u16 WriteNumericWidthPrefix(u8 *destination, s8 width)
    __asm__("func_08018CB8");
extern u16 WriteUnsignedNumberText(u8 *destination, u32 value)
    __asm__("func_08018ABC");

/* The byte owner is unresolved; keep the reload after the width callback. */
enum { SINGLE_DIGIT_WIDTH_PREFIX = 8 };

/* Complete [0x080193CC, 0x080193FC): 48 bytes, 19 instructions. */
u32 WriteStoredByteNumberText(u8 *destination)
{
    StoredTextByteView *state = &StoredTextByte;
    u8 *cursor = destination;

    if (state->value < 10)
        cursor += WriteNumericWidthPrefix(cursor, SINGLE_DIGIT_WIDTH_PREFIX);
    WriteUnsignedNumberText(cursor, state->value);
    return 0;
}
