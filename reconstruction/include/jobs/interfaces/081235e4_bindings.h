#ifndef SCENE_ROSTER_CLEANUP_H
#define SCENE_ROSTER_CLEANUP_H
typedef unsigned char u8;
typedef unsigned int u32;
struct SceneSaveBlock { u8 unknown0[0x3c24]; u32 pending_operations; };
extern void *gSceneRestoreChild;
extern u8 gSceneRestoreBuffer[],gSceneRestoreVram[];
extern const u8 gSceneRestoreResource[];
extern struct SceneSaveBlock gSceneSaveBlock;
extern void DestroySceneRestoreChild(void **child);
extern void ReleaseCurrentSceneState(void);
extern void RefreshSceneRestoreResources(void);
extern void DecodeSceneRestoreResource(void *destination,const void *source);
extern void CpuFastSetSceneRestore(const void *source,void *destination,u32 control);
extern u32 ReadSceneRestoreFlag(u32 flag);
extern void UpdateCurrentContentFlag(u32 enabled);
extern void RefreshSceneRestoreDisplay(void);
extern void CompactSavedUnitRoster(void);
extern void EnsureSceneRestoreActor(void);

#endif
