#ifndef SCENE_MODE_INTERFACES_H
#define SCENE_MODE_INTERFACES_H
#include "ffta/unsigned_types.h"
typedef struct { u8 before_identity[4]; u8 identity; u8 before_flags[35]; u16 flags; u8 tail[222]; } SceneUnit;
typedef struct { u8 before_units[128]; SceneUnit units[24]; u8 before_pending[0x3c24 - 0x1940]; u32 pending_operations; u8 before_mode_marker[3]; u8 mode_marker; u8 before_reference[2]; u16 reference_3c2e; u8 before_reference_3c9c[0x6c]; u16 reference_3c9c; u8 marker_3c9e; u8 marker_3c9f; } SceneSave;
typedef struct { u8 before_counters[0xa8]; u8 counter_a8; u8 counter_a9; u8 counter_aa; u8 before_reference[0x1bd6 - 0xab]; u16 reference_1bd6; } SceneContent;
typedef struct { u8 before_fields[0x94]; u16 field_94; u16 field_96; } SceneRuntime;
/* Callback addresses are stored here; their later execution ABI is not inferred. */
typedef void (*SceneContinuation)(void);
typedef void (*SceneClearRoutine)(void *destination, u32 byte_count);
extern SceneSave gSceneSave;
extern SceneContent gSceneContent;
extern SceneRuntime gSceneRuntime;
extern u8 gSceneUnitsToClear[3168];
extern u32 gSceneObjectCell;
extern u8 gSceneTaskGroup;
extern SceneClearRoutine const gSceneClearRoutine;
extern void WriteSceneSaveByte(u32 index, u32 value);
extern void SetSceneGameFlag(u16 flag, u32 value);
extern u32 ReadSceneGameFlag(u32 flag);
extern void RestorePreviousSceneMode(void);
extern void ResetSceneUnits(void);
extern void ClearSceneObject(u32 *cell);
extern void InitializeSceneObject(u32 *cell, u32 zero);
extern void EnsureSceneRuntimeObject(void);
extern void FinishSceneUnitReset(void);
extern void AttachSceneContinuation(void *group, u32 slot, SceneContinuation callback);
extern void SceneCoreCallback(void);
extern void BattleFrameCallback(void);
extern void SceneAuxiliaryCallback(void);
extern void SceneFinishCallback(void);
extern void UnitSelectionCallback(void);
extern void MissionSceneCallback(void);
extern void MissionSceneFinalCallback(void);
extern void BattleSceneCallback(void);
extern void BattleSceneFinalCallback(void);
extern void CollectionSceneCallback(void);
extern void SaveSceneCallback(void);
extern void GameControllerCallback(void);
extern void ScenePolicyCallback(void);
typedef char scene_unit_stride_is_264[(sizeof(SceneUnit)==264)?1:-1];
typedef char scene_units_end_is_1940[((u32)&((SceneSave*)0)->before_pending==0x1940)?1:-1];
typedef char pending_offset_is_3c24[((u32)&((SceneSave*)0)->pending_operations==0x3c24)?1:-1];
typedef char reference_offset_is_3c9c[((u32)&((SceneSave*)0)->reference_3c9c==0x3c9c)?1:-1];

#endif
