#ifndef MISSION_SELECTION_CONTROLLER_H
#define MISSION_SELECTION_CONTROLLER_H
#include "ffta/unsigned_types.h"
struct MissionLabel {
    const void *definition;
    u16 width, height;
    u8 unknown8[8];
};
struct MissionSelectionContext {
    u8 unknown0[0x119d];
    u8 message;
    u8 unknown119e[4];
    u8 continuation;
    u8 unknown11a3[0x147c - 0x11a3];
    struct MissionLabel title, subtitle;
    u8 unknown149c[0x14b4 - 0x149c];
};
struct MissionSaveView { u8 unknown0[0x219e]; u16 active_mission; };
extern struct MissionSelectionContext *gMissionSelection;
extern struct MissionSaveView gMissionSave;
extern u8 gSceneActive;
extern u8 gRuntimeInterface[];
extern const u8 gMissionTitle[], gMissionSubtitle[];
extern void (*gMissionClear)(void *,u32);
extern void *AllocateMissionContext(u32);
extern void FreeMissionContext(void *);
extern void ConfigureMissionRuntime(void *,u32,u32,u32,u32,u32);
extern void InitializeMissionLabel(struct MissionLabel *,const void *,u16,u16);
extern void SetupMissionContext(struct MissionSelectionContext *);
extern u32 StepMissionSelection(void);
extern u32 StepMissionDetails(void);
extern u32 StepMissionTransaction(void);
extern u32 StepMissionConfirmation(void);
extern u32 PollMissionContinuation(void);
extern u32 StepMissionCommit(void);
extern void DispatchMissionContinuation(u32);
extern void CommitMissionContinuation(void);
extern void TickMissionInterface(void);
typedef char MissionContextSize[sizeof(struct MissionSelectionContext)==0x14b4?1:-1];
typedef char MissionTitleOffset[((u32)&((struct MissionSelectionContext *)0)->title==0x147c)?1:-1];

#endif
