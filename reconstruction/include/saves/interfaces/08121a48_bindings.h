#ifndef CORE_REGION_00121A48_INTERFACES_H
#define CORE_REGION_00121A48_INTERFACES_H
#include "ffta/unsigned_types.h"
extern void SetGameFlag(u32, u32);
extern void WriteSceneControl(u32, u32);
extern void EnterSceneMode(void);
extern void BeginSceneAction(u32);
extern u32 ReadBattleContext(void);
extern u32 ConfigureSceneAction(u32, u32);
extern void ContinueSceneMode(u32);
extern void PrepareEffect(void);
extern void NotifySceneCode(u32);
extern void CompleteSceneTransition(void);










#endif
