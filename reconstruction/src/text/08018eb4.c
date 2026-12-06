#include "text/record_callbacks.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018EB4.c
 * Original SHA-256: 4d42a4b3d0db37e63af114b0886a874faf228df94d044db6f32e23e436f2d0aa
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

enum {
    MISSION_REQUIRED_ITEM_A_PROPERTY = 42,
    MISSION_REQUIRED_ITEM_B_PROPERTY = 44,
    MISSION_REQUIRED_ITEM_A_TEXT_CODE = 0x16,
    MISSION_REQUIRED_ITEM_B_TEXT_CODE = 0x17,
    MISSION_REQUIRED_ITEM_A_FORMATTED_CODE = 0x24,
    MISSION_REQUIRED_ITEM_B_FORMATTED_CODE = 0x25,
    MISSION_REQUIREMENT_SUFFIX_INDEX = 66,
};

/* 0x08018EB4..0x08018FF0: 316 bytes. */
typedef struct __attribute__((packed)) {
    u16 id : 10;
    u16 unknown_0a : 6;
} PackedMissionTextSelectionIdView;

typedef struct {
    PackedMissionTextSelectionIdView *current;
    u32 unknown_04;
    u32 unknown_08;
    u16 id;
} MissionTextSelectionView;

extern MissionTextSelectionView MissionTextSelection __asm__("g_state_020020D0");
extern const u8 *const DefaultContentTextPointers[] __asm__("g_table_08526680");
extern const u8 *const RequirementContentTextPointers[] __asm__("g_table_085567F0");

extern u32 ReadMissionPropertyWideSelector(u16 id, u32 property_selector) __asm__("func_080CE4DC");
extern const u8 *LookupOffset123ContentTextWideIndex(u32 id) __asm__("func_080CB524");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *text) __asm__("func_08018C24");
extern u16 WriteTextControlL(u8 *destination, u32 control_value) __asm__("func_08018C94");

#define CURRENT_MISSION_TEXT_ID \
    (MissionTextSelection.current \
        ? MissionTextSelection.current->id : MissionTextSelection.id)


u32 WriteMissionRequiredItemContentText(u8 *destination, u8 code)
{
    u8 *cursor = destination;
    u32 item_property = MISSION_REQUIRED_ITEM_A_PROPERTY;
    u16 required_item_id;

    switch (code) {
    case MISSION_REQUIRED_ITEM_A_TEXT_CODE:
    case MISSION_REQUIRED_ITEM_A_FORMATTED_CODE:
        item_property = MISSION_REQUIRED_ITEM_A_PROPERTY;
        break;
    case MISSION_REQUIRED_ITEM_B_TEXT_CODE:
    case MISSION_REQUIRED_ITEM_B_FORMATTED_CODE:
        item_property = MISSION_REQUIRED_ITEM_B_PROPERTY;
        break;
    }

    required_item_id = ReadMissionPropertyWideSelector(CURRENT_MISSION_TEXT_ID, item_property);
    if (required_item_id == 0) {
        CopyEncodedTextToBuffer(cursor, DefaultContentTextPointers[0]);
    } else {
        u16 format_item_id = 0;
        u32 formatted_item_property = 0;

        switch (code) {
        case MISSION_REQUIRED_ITEM_A_FORMATTED_CODE:
            formatted_item_property = MISSION_REQUIRED_ITEM_A_PROPERTY;
            break;
        case MISSION_REQUIRED_ITEM_B_FORMATTED_CODE:
            formatted_item_property = MISSION_REQUIRED_ITEM_B_PROPERTY;
            break;
        }
        if (formatted_item_property != 0)
            format_item_id = ReadMissionPropertyWideSelector(CURRENT_MISSION_TEXT_ID, formatted_item_property);

        if (format_item_id != 0)
            cursor += WriteTextControlL(cursor, 3);
        cursor += CopyEncodedTextToBuffer(cursor, LookupOffset123ContentTextWideIndex(required_item_id));

        if (formatted_item_property != 0 &&
            ReadMissionPropertyWideSelector(CURRENT_MISSION_TEXT_ID, formatted_item_property + 1) != 0)
            cursor += CopyEncodedTextToBuffer(cursor, RequirementContentTextPointers[MISSION_REQUIREMENT_SUFFIX_INDEX]);

        if (format_item_id != 0)
            WriteTextControlL(cursor, 0);
    }
    return 0;
}
