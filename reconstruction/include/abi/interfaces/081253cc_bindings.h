#include "ffta/unsigned_types.h"
struct Unit;
struct SceneContentSave { u8 unknown_00[0x3c2a]; u8 selector; };
struct SceneContentDefinition { u8 unknown_00[8]; u16 flags; u16 unknown_0a; };
struct SceneTransitionControl {
    u8 unknown_00;
    u8 state;
    u8 unknown_02[146];
    u16 flags;
    u16 mode;
};
extern struct SceneContentSave gSceneContentSave;
extern const struct SceneContentDefinition gSceneContentDefinitions[];
extern struct SceneTransitionControl gSceneTransitionControl;
extern struct Unit *FindUnitPoolRecordById(u32);
extern void *GetContentConsumerContext(void);
extern void *ResolveContentConsumerSelection(void *,struct Unit *);
extern void SetUnitStateEDBit7(struct Unit *,u8);
extern void UpdateSceneEntityActions(u8);
