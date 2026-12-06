/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08049ED0.c
 * Original SHA-256: 69f9fa19a41b09eeb258d48ff9d2895cac336f95f8d84ee78e5e259368f55523
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

enum MissionExpiryPanelCapacity {
    MISSION_EXPIRY_PANEL_CAPACITY = 16,
    MISSION_EXPIRY_PANEL_LAST_SLOT = 15
};

typedef struct {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
    u8 unknown_02[2];
} __attribute__((packed)) MissionPanelRecordView;

typedef struct {
    u8 unknown_00[0x24];
    MissionPanelRecordView *missions[MISSION_EXPIRY_PANEL_CAPACITY];
    u8 unknown_64[0x48];
    u8 count;
} MissionExpiryPanelView;

typedef struct {
    void *unknown_00;
    MissionExpiryPanelView *panel;
} MissionExpiryMenuState;

typedef struct {
    u8 unknown_00[2];
    u8 unknown_10 : 3;
    u8 icon_group : 3;
    u8 unknown_16 : 2;
    u8 unknown_03[0x43];
} __attribute__((packed)) MissionPanelDefinitionView;

extern MissionExpiryMenuState *gMissionExpiryMenuState __asm__("g_state_03002810");
extern const MissionPanelDefinitionView gMissionPanelDefinitions[] __asm__("g_table_0855AE4C");
extern s32 SavedProgressCounterSnapshotChanged(void) __asm__("func_08035FC4");
extern void CaptureSavedProgressCounterSnapshot(void) __asm__("func_08035F8C");
extern u32 AdvanceAndCollectExpiredMissionRecords(MissionPanelRecordView **missions, u32 limit, u8 advance) __asm__("func_080D1C94");

/* Complete target: [0x08049ED0, 0x08049FB2), 226 bytes. */
s32 RemoveMissionPanelIdAndReadNextIconGroup(u16 excluded_mission_id) __asm__("func_08049ED0");
s32 RemoveMissionPanelIdAndReadNextIconGroup(u16 excluded_mission_id)
{
    s32 slot;
    MissionPanelRecordView *mission;
    u16 mission_id;

    for (slot = 0; slot <= MISSION_EXPIRY_PANEL_LAST_SLOT; slot++) {
        mission = gMissionExpiryMenuState->panel->missions[slot];
        if (mission != 0 && mission->mission_id == excluded_mission_id)
            gMissionExpiryMenuState->panel->missions[slot] = 0;
    }

    for (slot = 0; slot <= MISSION_EXPIRY_PANEL_LAST_SLOT; slot++) {
        mission = gMissionExpiryMenuState->panel->missions[slot];
        if (mission != 0) {
            mission_id = mission->mission_id;
            if (mission_id != excluded_mission_id && mission_id != 0)
                return gMissionPanelDefinitions[mission_id].icon_group;
        }
    }

    if (SavedProgressCounterSnapshotChanged() != 0) {
        CaptureSavedProgressCounterSnapshot();
        if ((gMissionExpiryMenuState->panel->count =
             AdvanceAndCollectExpiredMissionRecords(gMissionExpiryMenuState->panel->missions, MISSION_EXPIRY_PANEL_CAPACITY, 1)) != 0) {
            for (slot = 0; slot <= MISSION_EXPIRY_PANEL_LAST_SLOT; slot++) {
                mission = gMissionExpiryMenuState->panel->missions[slot];
                if (mission != 0) {
                    mission_id = mission->mission_id;
                    if (mission_id != excluded_mission_id && mission_id != 0)
                        return gMissionPanelDefinitions[mission_id].icon_group;
                }
            }
        }
    }
    return -1;
}
