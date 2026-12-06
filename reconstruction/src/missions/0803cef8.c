#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0803CEF8.c; SHA256 f16fdb691dd481b4626e602df3f3eb3f428681cb8c79d767c0a94be582094706; upstream contributors; original notices retained; no additional license grant inferred. */

enum MissionRecordMenuCapacity {
    MISSION_MENU_PANEL_RECORD_COUNT = 16,
    MISSION_MENU_GROUP_COUNT = 30
};

typedef struct {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
    u8 unknown_02;
    u8 record_byte03;
} __attribute__((packed)) MissionMenuRecordPrefix;

typedef struct {
    u8 unknown_00[0x1D];
    u8 group;
    u8 unknown_1E[6];
    MissionMenuRecordPrefix *records[MISSION_MENU_PANEL_RECORD_COUNT];
} MissionRecordPanel;

typedef struct {
    u8 unknown_00;
    u8 flags;
    u8 unknown_02[10];
} MissionMenuGroupState;

typedef struct {
    u8 unknown_00[0xB0];
    MissionMenuGroupState groups[MISSION_MENU_GROUP_COUNT];
} MissionMenuGroupCollection;

typedef struct {
    MissionMenuGroupCollection *groups;
    MissionRecordPanel *panel;
} MissionRecordMenuContext;

typedef struct {
    u8 unknown_00[2];
    u8 unknown_10 : 3;
    u8 definition_kind : 3;
    u8 unknown_16 : 2;
    u8 unknown_03[0x43];
} __attribute__((packed)) MissionDefinitionKindView;

typedef struct {
    u16 index;
    u16 category;
    u16 order;
    u16 unknown_06;
    const void *label;
    u16 value;
    u8 kind;
    u8 record_byte03;
    u16 mission_id;
    u8 ordinal;
    u8 unknown_13;
} MissionRecordMenuEntry;

typedef struct {
    u8 unknown_00[4];
    u16 value;
    u8 unknown_06[2];
} MissionMenuValueRecord;

extern MissionRecordMenuContext *gMissionRecordMenu __asm__("g_state_03002810");
extern const MissionDefinitionKindView gMissionDefinitionKinds[] __asm__("g_table_0855AE4C");
extern const void *const gMissionLabelPointers[] __asm__("g_table_0855A64C");
extern const MissionMenuValueRecord gMissionMenuValueRecords[] __asm__("data_08391B58");
extern const void *const gMissionMenuActionLabels[] __asm__("data_085668B0");

/* Complete target: [0x0803CEF8, 0x0803D034), 316 bytes, 147 instructions. */
s32 AppendMissionRecordMenuEntries(s32 *count, s32 group, MissionRecordMenuEntry *entries, u8 category) __asm__("func_0803CEF8");
s32 AppendMissionRecordMenuEntries(s32 *count, s32 group, MissionRecordMenuEntry *entries, u8 category)
{
    s32 total = 0;
    s32 index = *count;
    u8 ordinal;
    s32 slot;
    s32 mission_id;

    group--;
    ordinal = 0;
    for (slot = 0; slot <= 15; slot++) {
        MissionMenuRecordPrefix *record = gMissionRecordMenu->panel->records[slot];
        const MissionDefinitionKindView *definition = &gMissionDefinitionKinds[record->mission_id];
        if (record != 0 && record->mission_id != 0) {
            entries[index].index = index;
            entries[index].category = category;
            entries[index].order = gMissionRecordMenu->panel->group;
            entries[index].label = gMissionLabelPointers[record->mission_id];
            entries[index].value = gMissionMenuValueRecords[0].value;
            entries[index].kind = definition->definition_kind + 8;
            entries[index].record_byte03 = record->record_byte03;
            entries[index].mission_id = record->mission_id;
            entries[index].ordinal = ordinal++;
            index++;
            total++;
        }
    }

    if ((gMissionRecordMenu->groups->groups[group].flags & 5) == 5) {
        /* The entry func_0803CDAC builds five of, continuing its
         * gMissionMenuActionLabels sequence.  Each of those blocks sets mission_id first and
         * uses it for the value record and the mission_id member; here it is fixed. */
        mission_id = 0;
        entries[index].index = index;
        entries[index].category = 1;
        entries[index].order = index;
        entries[index].label = gMissionMenuActionLabels[7];
        entries[index].value = gMissionMenuValueRecords[mission_id].value;
        entries[index].kind = 12;
        entries[index].record_byte03 = 0xFF;
        entries[index].mission_id = mission_id;
        index++;
    }
    *count = index;
    return total;
}
