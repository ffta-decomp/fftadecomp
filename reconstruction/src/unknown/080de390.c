#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
struct ActorDirectionView { u8 unknown_00[31]; s8 direction; };
extern void ApplyActorMotionState(struct ActorDirectionView *, u32, s32, u32);
extern void ApplyActorFlagMasks(struct ActorDirectionView *, u16, u16);
extern void RefreshActorPresentation(struct ActorDirectionView *, u8);
void RestoreActorMotionPresentation(struct ActorDirectionView *actor)
{
    ApplyActorMotionState(actor, 1, actor->direction, 0);
    ApplyActorFlagMasks(actor, 0, 256);
    RefreshActorPresentation(actor, 1);
}
