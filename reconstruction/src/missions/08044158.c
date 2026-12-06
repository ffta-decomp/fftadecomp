/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08044158.c
 * Original SHA-256: 6f34283226b0da459ca7fe8af579721bc03e190738eec8e1bc0d116edf5abe45
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

enum MissionActionPanelCapacity { MISSION_ACTION_PANEL_RECORD_COUNT = 5 };

enum MissionActionPanelReason {
    MISSION_ACTION_PANEL_NONE = 0,
    MISSION_ACTION_PANEL_PRIMARY = 1,
    MISSION_ACTION_PANEL_SECONDARY = 2
};

typedef struct {
    u8 menu_slot_index : 3;
    u8 unknown_03 : 5;
    u8 unknown_08 : 7;
    u8 disabled : 1;
    u8 scene_selection : 5;
    u8 primary : 1;
    u8 secondary : 1;
    u8 unknown_17 : 1;
    u8 unknown_03_byte;
    u16 mission_id : 9;
    u16 unknown_29 : 7;
} __attribute__((packed)) MissionActionEntry;

typedef struct {
    u8 unknown_00[0x224];
    MissionActionEntry entries[MISSION_ACTION_PANEL_RECORD_COUNT];
} MissionActionCollection;

typedef struct {
    u8 unknown_00 : 1;
    u8 active : 1;
    u8 layer : 3;
    u8 unknown_05 : 3;
    u8 unknown_01[5];
    u16 x;
    u16 y;
    u8 unknown_0A[0x5C];
    u8 record_cursor;
    u8 reason;
    u8 unknown_68[0x26];
    u8 state : 3;
    u8 unknown_473 : 5;
} MissionActionPanel;

typedef struct {
    MissionActionCollection *actions;
    MissionActionPanel *panel;
    u8 unknown_08[0x7AC];
    u8 selection;
} MissionActionMenuState;

extern MissionActionMenuState *gMissionActionMenu __asm__("g_state_03002810");
u32 ActivateSelectedMissionActionSlot(MissionActionEntry *entry, u32 mode) __asm__("func_080445BC");
u32 GetSceneRecordPixelX(u8 selection) __asm__("func_08035A20");
u32 GetSceneRecordPixelY(u8 selection) __asm__("func_08035A44");
void ConfigureScenePanel(u32 mode) __asm__("func_08035844");

/* Complete target: [0x08044158, 0x080443EE), 662 bytes. */
u32 SelectPendingMissionActionPanel(u32 mode) __asm__("func_08044158");
u32 SelectPendingMissionActionPanel(u32 mode)
{
    s32 i;

    for (i = 0; i <= 4; i++) {
        MissionActionEntry *entries = gMissionActionMenu->actions->entries;
        if (mode == 0) {
            MissionActionEntry *entry = (MissionActionEntry *)
                (i * sizeof(*entries) + (u32)entries);
            if (entry->disabled) {
                continue;
            }
            if (entry->primary && entry->menu_slot_index && ActivateSelectedMissionActionSlot(entry, 1)) {
                gMissionActionMenu->panel->active = 1;
                gMissionActionMenu->panel->layer = 0;
                gMissionActionMenu->panel->x = GetSceneRecordPixelX(entry->scene_selection - 1) + 6;
                gMissionActionMenu->panel->y = GetSceneRecordPixelY(entry->scene_selection - 1) + 4;
                gMissionActionMenu->panel->state = 3;
                gMissionActionMenu->panel->reason = MISSION_ACTION_PANEL_PRIMARY;
                gMissionActionMenu->panel->record_cursor = i + 1;
                gMissionActionMenu->selection = 0;
                ConfigureScenePanel(0);
                return MISSION_ACTION_PANEL_PRIMARY;
            }
        } else {
            MissionActionEntry *entry = (MissionActionEntry *)
                (i * sizeof(*entries) + (u32)entries);
            if (entry->mission_id != 0) {
                if (entry->disabled) {
                    continue;
                }
                if (entry->primary && entry->menu_slot_index && ActivateSelectedMissionActionSlot(entry, 1)) {
                gMissionActionMenu->panel->active = 1;
                gMissionActionMenu->panel->layer = 0;
                gMissionActionMenu->panel->x = GetSceneRecordPixelX(entry->scene_selection - 1) + 6;
                gMissionActionMenu->panel->y = GetSceneRecordPixelY(entry->scene_selection - 1) + 4;
                gMissionActionMenu->panel->state = 3;
                gMissionActionMenu->panel->reason = MISSION_ACTION_PANEL_PRIMARY;
                gMissionActionMenu->panel->record_cursor = i + 1;
                gMissionActionMenu->selection = 0;
                ConfigureScenePanel(0);
                return MISSION_ACTION_PANEL_PRIMARY;
                }
            }
        }
        {
            MissionActionEntry *entry = (MissionActionEntry *)
                (i * sizeof(*entries) + (u32)entries);
            if (!entry->disabled && entry->secondary && entry->menu_slot_index && entry->scene_selection) {
                gMissionActionMenu->panel->active = 1;
                gMissionActionMenu->panel->layer = 0;
                gMissionActionMenu->panel->x = GetSceneRecordPixelX(entry->scene_selection - 1) + 6;
                gMissionActionMenu->panel->y = GetSceneRecordPixelY(entry->scene_selection - 1) + 4;
                gMissionActionMenu->panel->state = 3;
                gMissionActionMenu->panel->reason = MISSION_ACTION_PANEL_SECONDARY;
                gMissionActionMenu->panel->record_cursor = i + 1;
                gMissionActionMenu->selection = 0;
                ConfigureScenePanel(0);
                return MISSION_ACTION_PANEL_SECONDARY;
            }
        }
    }
    return MISSION_ACTION_PANEL_NONE;
}
