#ifndef MISSION_MENU_OPERATION_H
#define MISSION_MENU_OPERATION_H
#include "ffta/unsigned_types.h"
typedef signed short s16;
struct MissionMenuView {
    u8 unknown0[0x1198];
    u8 parent_mode, state, continuation, secondary_continuation, unknown119c, message;
};
struct MissionKeys { u16 held, pressed; };
extern struct MissionMenuView *gMissionMenu;
extern struct MissionKeys gMissionKeys;
extern u8 gMissionRuntime[];
extern void ResetMissionMenuInput(void);
extern void ConfigureMissionMenuRuntime(void *,u32,u32,u32,u32,u32);
extern void InitializeMissionMenu(struct MissionMenuView *,u32);
extern u32 WaitMissionMenuPanel(void);
extern u32 PollMissionMenuOperation(void);
extern void OpenMissionMenu(u32);
extern u32 ReadMissionSelectionStatus(void);
extern void BeginMissionOperation(u32,u32);
extern u32 InitializeMissionOperation(int);
extern u32 ReadMissionSelectedIndex(void);
extern void CloseMissionMenu(void);
extern void SetMissionMenuMessage(u32);

#endif
