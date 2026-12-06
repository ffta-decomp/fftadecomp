#include "text/selection_formatters.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801984C.c
 * Original SHA-256: d3fd164ffd92ace2f2092c46329ddcaea62f3d852c5bff7b0d234208f4933d81
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

/* 0x0801984C..0x080198D4: 136 bytes. */
typedef struct {
    u8 unknown_00[4];
    u8 selection[2];
} SelectedFlagTextStateView;

typedef struct {
    u8 unknown_00[7];
    u8 flags;
    u8 unknown_08[8];
} TextFlagRecordView;

extern SelectedFlagTextStateView *SelectedFlagTextState __asm__("g_state_020020D0");
extern const TextFlagRecordView TextFlagRecords[] __asm__("g_table_08521214");
extern const u8 *const FlagTextPointers[] __asm__("data_08391850");
extern u16 CopyEncodedTextToBuffer(u8 *, const u8 *) __asm__("func_08018C24");

/* Flag meanings and the selection-record owner remain unresolved. */
enum { FIRST_FLAG_TEXT_SELECTION_CODE = 0x49,
       FLAG_TEXT_BIT_COUNT = 8, FLAG_TEXT_SEPARATOR_INDEX = 8 };

static inline u8 SelectFlagTextSlot(u8 code)
{
    return code != FIRST_FLAG_TEXT_SELECTION_CODE;
}


int WriteSelectedRecordFlagListText(u8 *destination, u8 code)
{
    const SelectedFlagTextStateView *state = SelectedFlagTextState;
    u8 *cursor = destination;
    u8 slot = SelectFlagTextSlot(code);
    const u8 *selections = state->selection;
    u8 selection = selections[slot];

    if (selection) {
        const TextFlagRecordView *entry = &TextFlagRecords[selection];

        if (entry->flags) {
            int index = 0;
            const u8 *const *strings = FlagTextPointers;
            const u8 *const *text = strings;

            for (; index < FLAG_TEXT_BIT_COUNT; text++, index++) {
                if ((entry->flags >> index) & 1) {
                    cursor += CopyEncodedTextToBuffer(cursor, *text);
                    cursor += CopyEncodedTextToBuffer(cursor, strings[FLAG_TEXT_SEPARATOR_INDEX]);
                }
            }
            cursor[-2] = 0;
        }
    }
    return 0;
}
