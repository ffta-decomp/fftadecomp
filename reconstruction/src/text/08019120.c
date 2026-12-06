/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019120.c
 * Original SHA-256: 533e4dc9b43076875544ae2a53955c584cd3c76253f53b9f81e5b8c50eac78cf
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

typedef struct __attribute__((packed)) PackedTextMissionStatusView {
    u16 mission_id : 10;
    u16 unknown_0a : 6;
    u8 flags;
} PackedTextMissionStatusView;

typedef struct TextMissionStatusSelectionView {
    const PackedTextMissionStatusView *current;
} TextMissionStatusSelectionView;

extern TextMissionStatusSelectionView TextMissionStatusSelection __asm__("g_state_020020D0");
extern const u8 *const ContentTextPointers[] __asm__("g_table_085567F0");
extern u8 ResolveSceneSelectorByteView(u8 value) __asm__("func_08036350");
extern u8 CountStatusRecordsWithBits0And1(void) __asm__("func_080CECF4");
extern u32 ReadAdjustedMissionProperty54(u16 mission_id, u8 slot, u8 entry)
    __asm__("func_080CEC78");
extern u16 WriteUnsignedNumberText(u8 *destination, u32 value) __asm__("func_08018ABC");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *source)
    __asm__("func_08018C24");

/* 08019120..080191B0: 144 bytes, 57 instructions. */
/* Source-local byte ABI for the scene selector is retained. Property 54
 * is scaled by 200 in the mission getter; its UI meaning is unresolved. */
enum { MISSION_STATUS_TEXT_MASK = 0x1C,
       MISSION_STATUS_EMPTY_TEXT_INDEX = 68,
       MISSION_PROPERTY54_SUFFIX_TEXT_INDEX = 732 };

u32 WriteSelectedMissionAdjustedProperty54Text(u8 *destination)
    __asm__("func_08019120");

u32 WriteSelectedMissionAdjustedProperty54Text(u8 *destination)
{
    TextMissionStatusSelectionView *selection = &TextMissionStatusSelection;
    const PackedTextMissionStatusView *mission_record = selection->current;
    u8 *output = destination;

    if (!(mission_record->flags & MISSION_STATUS_TEXT_MASK)) {
        CopyEncodedTextToBuffer(output, ContentTextPointers[MISSION_STATUS_EMPTY_TEXT_INDEX]);
    } else {
        u16 id = mission_record->mission_id;
        u8 index = ResolveSceneSelectorByteView(((u8 *)selection)[-0x167]);
        u8 count = CountStatusRecordsWithBits0And1();
        u16 value = ReadAdjustedMissionProperty54(id, index, count);
        u16 length = WriteUnsignedNumberText(output, value);

        output += length;
        CopyEncodedTextToBuffer(output, ContentTextPointers[MISSION_PROPERTY54_SUFFIX_TEXT_INDEX]);
    }
    return 0;
}
