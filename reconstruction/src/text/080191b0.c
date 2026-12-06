/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080191B0.c
 * Original SHA-256: 50849da3067898c054359280d01816cb6c38074abb8788333cb6ce7ba5180d2a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

typedef struct __attribute__((packed)) PackedTextMissionIdView {
    u16 mission_id : 10;
    u16 unknown_0a : 6;
} PackedTextMissionIdView;

typedef struct TextMissionScriptSelectionView {
    const PackedTextMissionIdView *current;
    u32 unknown_04;
    u32 unknown_08;
    u16 mission_id;
    u8 unknown_0e[0xa4];
    u8 script_text_mode;
    u8 unknown_b3;
    u8 use_script_text;
} TextMissionScriptSelectionView;

extern TextMissionScriptSelectionView TextMissionScriptSelection __asm__("g_state_020020D0");
extern const u8 *const MissionIndexedTextPointers[] __asm__("g_table_0855A64C");
/* Retain this caller pointer view of the selected producer U32 return. */
extern const u8 *LookupSelectedScriptTextPointer(u8 mode) __asm__("func_080CEB34");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *text)
    __asm__("func_08018C24");

#define CURRENT_TEXT_MISSION_ID \
    (TextMissionScriptSelection.current \
        ? TextMissionScriptSelection.current->mission_id : TextMissionScriptSelection.mission_id)

/* 080191B0..0801920A: 90 bytes, 38 instructions. */
u32 WriteSelectedMissionOrScriptText(u8 *destination) __asm__("func_080191B0");

u32 WriteSelectedMissionOrScriptText(u8 *destination)
{
    if (TextMissionScriptSelection.use_script_text != 0) {
        CopyEncodedTextToBuffer(destination, LookupSelectedScriptTextPointer(TextMissionScriptSelection.script_text_mode));
    } else {
        CopyEncodedTextToBuffer(destination, MissionIndexedTextPointers[CURRENT_TEXT_MISSION_ID]);
    }
    return 0;
}
