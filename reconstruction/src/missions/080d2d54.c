/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/080D2D54.c
 * Original SHA-256: cff55dbc5e7d9bac68db2e69e2073f6059daa8a8dfbd0ffc0728a670d27ad37c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u16 mission_id : 10;
    u16 unknown_id : 6;
    u8 unknown_flags_low : 2;
    u8 status : 3;
    u8 unknown_flags_high : 3;
} __attribute__((packed)) MissionRecordIdStatusView;

typedef struct {
    u8 unknown_00[0x41];
    u16 flags;
    u8 unknown_43[3];
} __attribute__((packed)) MissionDefinitionRuleView;

typedef struct MissionRecordNode {
    MissionRecordIdStatusView *record;
    u32 unknown_04;
    struct MissionRecordNode *next;
} MissionRecordNode;

typedef struct {
    u8 unknown_0000[0x28c8];
    MissionRecordNode *head;
} MissionRecordListHeadView;

extern MissionRecordListHeadView gMissionRecordList __asm__("g_state_02000000");
extern const MissionDefinitionRuleView gMissionDefinitionRules[] __asm__("g_table_0855AE4C");

/* Target: complete [0x080D2D54, 0x080D2DE0), 140 bytes, 62 instructions. */
enum { MISSION_RECORD_RETAINED_STATUS = 3 };

MissionRecordIdStatusView *FindNonretainedMissionRecordForRule(void) __asm__("func_080D2D54");
MissionRecordIdStatusView *FindNonretainedMissionRecordForRule(void)
{
    MissionRecordNode *head = gMissionRecordList.head;
    MissionRecordNode *node;

    if (head == 0)
        return 0;
    node = head;
    do {
        u16 mission_id = node->record->mission_id;
        const MissionDefinitionRuleView *entry = &gMissionDefinitionRules[mission_id];

        if ((u16)(mission_id - 0x184) <= 8) {
            MissionRecordIdStatusView *record = node->record;
            if (record->status != MISSION_RECORD_RETAINED_STATUS)
                return record;
        }
        if ((entry->flags & 0x1000) != 0) {
            MissionRecordIdStatusView *record = node->record;
            if (record->status != MISSION_RECORD_RETAINED_STATUS)
                return record;
        }
        node = node->next;
    } while (node != 0);
    return 0;
}
