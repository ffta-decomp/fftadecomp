#ifndef MISSION_CANCELLATION_H
#define MISSION_CANCELLATION_H
#include "ffta/unsigned_types.h"
struct ParticipantView { u8 unknown0[22]; u16 field22; };
struct MissionOperationView {
    u8 unknown0[0x119f];
    u8 selection_flag;
    u8 cancellation_active;
    u8 unknown11a1[8];
    u8 operation_count;
    u8 unknown11aa[2];
    void *operations[16];
    u8 unknown11ec[0x1450-0x11ec];
    void *selected_mission;
    struct ParticipantView *selected_participant;
};
struct SaveSceneView { u8 unknown0[0x1f69]; u8 selector; };
extern struct MissionOperationView *gMissionOperation;
extern struct SaveSceneView gMissionSave;
extern u8 gMissionRuntime[];
extern void ResetSelectedMission(void);
extern u32 ResolveCurrentSceneSelector(u32 selector);
extern u32 EnumerateMissionOperations(void **output,u32 capacity,u32 slot);
extern void ConfigureMissionRuntime(void *,u32,u32,u32,u32,u32);
extern void SetMissionDisplayOptions(u32,u32,u32,u32);
extern void OpenMissionChooser(u32 mode);
extern void SetMissionChooserEntries(void **entries,int count);
typedef char count_offset[(unsigned long)&((struct MissionOperationView *)0)->operation_count==0x11a9?1:-1];
typedef char mission_offset[(unsigned long)&((struct MissionOperationView *)0)->selected_mission==0x1450?1:-1];

#endif
