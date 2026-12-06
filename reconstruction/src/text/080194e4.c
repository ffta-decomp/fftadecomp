#include "text/mission_pair_text.h"
#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080194E4.c; SHA256 ca73c465ae69e342ccaacbcbb80f9b3dc0fc4314bc0f6a9384d5ecffb1f0128a; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct __attribute__((packed)) {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
    u8 unknown_02[6];
    u16 item_ids[2];
} MissionItemTextRecordView;

typedef struct {
    MissionItemTextRecordView *current;
} MissionItemTextSelectionView;

extern MissionItemTextSelectionView MissionItemTextSelection __asm__("g_state_020020D0");
extern const u8 *const ContentTextPointers[] __asm__("g_table_08526680");
extern const u8 *const RequirementContentTextPointers[] __asm__("g_table_085567F0");
extern u32 ReadMissionPropertyByteSelectorView(u16 mission_id, u8 field) __asm__("func_080CE4DC");
extern s32 ReadItemPropertySignedResultView(u16 entry, u8 selector) __asm__("func_080CA7A4");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *text) __asm__("func_08018C24");

/* The current record carries a ten-bit mission ID. The selected getter's
 * selectors test mission flag bits; their UI wording remains unconfirmed.
 * Keep this source's partial record layout and call-site type views. */
enum {
    ITEM_PAIR_FIRST_TEXT_CODE = 0x82,
    MISSION_ITEM_PAIR_FLAG_A_PROPERTY = 61,
    MISSION_ITEM_PAIR_FLAG_B_PROPERTY = 62,
    REQUIREMENT_PLACEHOLDER_TEXT_INDEX = 38,
    LAST_DIRECT_ITEM_ID = 375,
    EXTENDED_ITEM_TEXT_OFFSET = 123,
    ITEM_NAME_PROPERTY = 0
};

/* Complete target: [0x080194E4, 0x08019574), 144 bytes, 58 instructions.
 * Target bytes:
 * 70b5061c0906090e03480468822905d100253d2304e00000d020000201253e23
 * 227860780321084000021043191cb4f0e3ff002806d00248983001681ee00000
 * f067550868002018017a407a02020a43002a01d100210de00348824206d8101c
 * 0021b1f02df903e077010000101c7b300004010c0548890009180968301cfff7
 * 5ffb002070bc02bc0847000080665208
 */

u32 WriteSelectedMissionItemPairText(u8 *destination, u8 field)
{
    MissionItemTextRecordView *record = MissionItemTextSelection.current;
    u32 index;
    u32 mission_flag_selector;
    u16 item_id;
    u16 text_index;

    if (field == ITEM_PAIR_FIRST_TEXT_CODE) {
        index = 0;
        mission_flag_selector = MISSION_ITEM_PAIR_FLAG_A_PROPERTY;
    } else {
        index = 1;
        mission_flag_selector = MISSION_ITEM_PAIR_FLAG_B_PROPERTY;
    }

    if (ReadMissionPropertyByteSelectorView(record->mission_id, mission_flag_selector)) {
        CopyEncodedTextToBuffer(destination, RequirementContentTextPointers[REQUIREMENT_PLACEHOLDER_TEXT_INDEX]);
        return 0;
    }

    item_id = record->item_ids[index];
    if (item_id == 0)
        text_index = 0;
    else if (item_id <= LAST_DIRECT_ITEM_ID)
        text_index = ReadItemPropertySignedResultView(item_id, ITEM_NAME_PROPERTY);
    else
        text_index = item_id + EXTENDED_ITEM_TEXT_OFFSET;
    CopyEncodedTextToBuffer(destination, ContentTextPointers[text_index]);
    return 0;
}
