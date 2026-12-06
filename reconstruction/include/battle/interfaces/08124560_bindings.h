#include "ffta/unsigned_types.h"
typedef signed int s32;
struct SceneUnit { u8 unknown_00[40]; u16 flags; u8 unknown_2a[204]; u8 x; u8 y; u8 facing; u8 previous_x; u8 previous_y; u8 unknown_fb[13]; };
struct SceneActor { struct SceneUnit *unit; };
struct ContentPlacementRecord { u8 unknown_00[16]; const u8 *positions; u8 unknown_14[20]; };
typedef char UnitStrideCheck[sizeof(struct SceneUnit) == 264 ? 1 : -1];
typedef char UnitXCheck[(unsigned)&((struct SceneUnit *)0)->x == 246 ? 1 : -1];
typedef char PlacementStrideCheck[sizeof(struct ContentPlacementRecord) == 40 ? 1 : -1];
extern u32 ResolveSceneUnitByEncodedId(u32 id);
extern u8 *FindUnitPoolRecordById(u32 id);
extern void *GetContentConsumerContext(void);
extern struct SceneActor *FindExistingActor(void *context, struct SceneUnit *unit);
extern u16 ReadCurrentContentIndex(void);
extern struct SceneActor *FindSceneUnitByStatusPriority(void);
extern u32 DetermineSceneFacing(u8 x, u8 y, u8 reference_x, u8 reference_y);
extern struct SceneActor *FindOrCreateBattleActor(void *context, struct SceneUnit *unit);
extern void SetUnitStateEDBit7(struct SceneUnit *unit, u8 set);
extern void ReapplySceneActorState(struct SceneActor *actor, u8 update_facing, u8 facing);
