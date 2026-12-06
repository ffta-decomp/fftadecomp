#include "text/mission_pair_text.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019574.c
 * Original SHA-256: 807ae0968449791892ffc63c93bf4c96389dfa24b75c0cd25a36d0ee0182245b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

typedef struct __attribute__((packed)) {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
    u8 unknown_02[10];
    u16 paired_text_ids[2];
} MissionMappedTextRecordView;

typedef struct {
    const MissionMappedTextRecordView *record;
} MissionMappedTextSelectionView;

extern MissionMappedTextSelectionView MissionMappedTextSelection __asm__("g_state_020020D0");
extern const char *const RequirementContentTextPointersCharView[] __asm__("g_table_085567F0");
extern const char *const ContentTextPointersCharView[] __asm__("g_table_08526680");
extern u32 ReadMissionPropertyWideSelectorView(u16 identifier, u32 selector) __asm__("func_080CE4DC");
extern u8 ReadGameFlag(u16 index) __asm__("func_080C9540");
extern const char *LookupPairedTextByWideIdCharView(u32 identifier) __asm__("func_080CB4E0");
extern void CopyEncodedTextVoidCharView(void *display, const char *text) __asm__("func_08018C24");

/* The current record carries a ten-bit mission ID. The selected getter's
 * selectors test mission flag bits; their UI wording remains unconfirmed.
 * Keep this source's partial record layout and call-site type views. */
enum {
    MAPPED_PAIR_FIRST_TEXT_CODE = 0x84,
    MISSION_MAPPED_PAIR_FLAG_A_PROPERTY = 63,
    MISSION_MAPPED_PAIR_FLAG_B_PROPERTY = 64,
    REQUIREMENT_PLACEHOLDER_TEXT_INDEX = 38,
    MAPPED_PAIR_TEXT_GAME_FLAG = 0x207
};

/* 08019574..080195F2: 126 bytes, 49 instructions. */

u32 WriteSelectedMissionMappedBytePairText(void *display, u8 code)
{
    const MissionMappedTextRecordView *record = MissionMappedTextSelection.record;
    u32 index;
    u32 selector;
    const char *text;

    if (code == MAPPED_PAIR_FIRST_TEXT_CODE) {
        index = 0;
        selector = MISSION_MAPPED_PAIR_FLAG_A_PROPERTY;
    } else {
        index = 1;
        selector = MISSION_MAPPED_PAIR_FLAG_B_PROPERTY;
    }

    if (ReadMissionPropertyWideSelectorView(record->mission_id, selector)) {
        text = RequirementContentTextPointersCharView[REQUIREMENT_PLACEHOLDER_TEXT_INDEX];
    } else {
        /* Only the low byte of the selected halfword is used. */
        u8 identifier = record->paired_text_ids[index];

        if (!identifier || !ReadGameFlag(MAPPED_PAIR_TEXT_GAME_FLAG))
            text = ContentTextPointersCharView[0];
        else
            text = LookupPairedTextByWideIdCharView(identifier);
    }
    CopyEncodedTextVoidCharView(display, text);
    return 0;
}
