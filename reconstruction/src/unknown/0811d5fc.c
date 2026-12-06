#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct SceneContext {u16 state;u8 unknown02[2];void *actor;};
struct ActorPerformanceWork {
    u8 unknown00[2];s16 x,y;u8 unknown06[2];
    void *actor,*scene_object,*resource,*secondary_a,*secondary_b,*performance,*overlay;
};
extern u16 gSceneDisplayFlags;
extern const u8 gSceneObjectDefinition[],gEffectResource[],gSecondaryA[],gSecondaryB[],gSceneOverlay[];
extern void ReadActorCoordinates(void*,s16*,s16*) asm("RetailCall_080DBDC8");
extern u32 SetSceneObjectPosition(u32,u32,u32,s16,s16) asm("RetailCall_080D49FC");
extern void *CreateSceneObject(u32,const void*,u32,u32) asm("RetailCall_080D4B64");
extern u32 ReadSceneLayerMask(u32) asm("RetailCall_080035A8");
extern void *StartEffectResource(const void*,void*) asm("RetailCall_080D3E9C");
extern void SetResourceParameter(void*,u32,u32) asm("RetailCall_080D3F84");
extern void *StartSecondaryResource(const void*,void*) asm("RetailCall_080D4704");
extern void *StartActorPerformance(void*,u32,u32,u32,void*) asm("RetailCall_080DBB14");
extern void *StartSceneOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080DFD8C");
extern void *PollSceneObject(void*,u32) asm("RetailCall_080D4D2C");
extern void *PollEffectResource(void*) asm("RetailCall_080D3F08");
extern void *PollSecondaryResource(void*) asm("RetailCall_080D4774");
extern void ClearSceneStage(void) asm("RetailCall_080D4020");
extern void *PollActorPerformance(void*) asm("RetailCall_080DBA5C");
typedef char WorkSize[(sizeof(struct ActorPerformanceWork)==36)?1:-1];
u32 AdvanceActorSevenFrameTwelveEffect(void*,struct SceneContext*,struct ActorPerformanceWork*) asm("RemainingBand43_0011D5FC");
u32 AdvanceActorSevenFrameTwelveEffect(void *owner,struct SceneContext *context,struct ActorPerformanceWork *work)
{
    s32 state=context->state;
    switch(state) {
    case 0:
        work->actor=context->actor;
        ReadActorCoordinates(work->actor,&work->x,&work->y);
        break;
    case 256: {
        u32 mask;
        SetSceneObjectPosition(1,3,0,0,0);
        work->scene_object=CreateSceneObject(1,gSceneObjectDefinition,812,7);
        mask=ReadSceneLayerMask(3);
        {
            u32 control=gSceneDisplayFlags;
            control|=mask;
            gSceneDisplayFlags=control;
        }
        work->resource=StartEffectResource(gEffectResource,owner);
        SetResourceParameter(work->resource,8,255);
        work->secondary_a=StartSecondaryResource(gSecondaryA,owner);
        work->secondary_b=StartSecondaryResource(gSecondaryB,owner);
        work->performance=StartActorPerformance(work->actor,7,12,0,owner);
        work->overlay=StartSceneOverlay(gSceneOverlay,1,4,0,owner);
        context->state++;
        break;
    }
    case 257: {
        u32 mask;
        work->scene_object=PollSceneObject(work->scene_object,1);
        if(work->scene_object) break;
        work->resource=PollEffectResource(work->resource);
        if(work->resource) break;
        work->secondary_a=PollSecondaryResource(work->secondary_a);
        if(work->secondary_a) break;
        work->secondary_b=PollSecondaryResource(work->secondary_b);
        if(work->secondary_b) break;
        mask=ReadSceneLayerMask(3);
        gSceneDisplayFlags&=~mask;
        ClearSceneStage();
        work->performance=PollActorPerformance(work->performance);
        if(work->performance) break;
        context->state++;
        break;
    }
    case 258:
        context->state=2;
        break;
    }
    return 0;
}
