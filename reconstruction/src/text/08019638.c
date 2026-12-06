#include "text/flag_count_text.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019638.c
 * Original SHA-256: 575815a5a012da2db7a66b4e617a9d62374b5dc08c2e84b454668fe03e83fbf1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

typedef struct {
    u8 unknown_00[0x1A];
    u16 flags;
} SelectedFlagCountRecordView;

extern SelectedFlagCountRecordView *SelectedFlagCountRecord __asm__("g_state_020020D0");
extern u16 WriteNumericWidthPrefix(u8 *destination, s8 width) __asm__("func_08018CB8");
extern u16 WriteUnsignedNumberText(u8 *destination, u32 value) __asm__("func_08018ABC");

/* The global is a pointer object here. The flags' individual meanings are
 * unknown; count all sixteen bits and retain the numeric width token. */
enum {
    SELECTED_FLAG_COUNT_BITS = 16,
    SINGLE_DIGIT_LIMIT = 10,
    SINGLE_DIGIT_PREFIX_WIDTH = 8
};

/* 08019638..08019680: 72 bytes. */

u32 WriteSelectedFlagCountText(u8 *destination)
{
    SelectedFlagCountRecordView *state = SelectedFlagCountRecord;
    u8 *cursor = destination;
    s32 count = 0;
    s32 bit;

    for (bit = 0; bit < SELECTED_FLAG_COUNT_BITS; bit++) {
        if ((state->flags >> bit) & 1)
            count++;
    }

    if (count < SINGLE_DIGIT_LIMIT)
        cursor += WriteNumericWidthPrefix(cursor, SINGLE_DIGIT_PREFIX_WIDTH);
    WriteUnsignedNumberText(cursor, count);
    return 0;
}
