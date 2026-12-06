/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct SceneObjectView { u8 unknown00[16]; u8 flags; };
struct SceneStateView { u8 unknown00[29]; u8 mode; u16 scene_id; u8 unknown20[1424]; void *handle; };
extern struct SceneStateView *SceneStatePointerView __asm__("Import_080608E0_StatePointer");
extern u32 RetailCall_08011860(void *);
extern void RetailCall_08017d18(void *,u32);
extern void RetailCall_08017e28(struct SceneObjectView *);
extern void RetailCall_08013390(void *);
extern void SetGameFlag(u32,u32);

u32 AdvanceSceneInputAndSpecialFlag(void *context)
{
    void *primary=(u8 *)context+92;
    struct SceneObjectView *secondary=(struct SceneObjectView *)((u8 *)context+112);
    struct SceneStateView **root;
    if (!(u16)RetailCall_08011860(context))
        return 0;
    root=&SceneStatePointerView;
    RetailCall_08017d18(primary,(*root)->mode);
    if (secondary != 0) {
        secondary->flags &= 191;
        RetailCall_08017e28(secondary);
    }
    RetailCall_08013390((*root)->handle);
    if ((*root)->scene_id==0x479)
        SetGameFlag(0x581,1);
    return 1;
}
