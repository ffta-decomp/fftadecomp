#define ADDRESS_083A6CE4 0x083A6CE4
#define ADDRESS_088F469C 0x088F469C
#define ADDRESS_0894C7A4 0x0894C7A4
#define ADDRESS_0894D69C 0x0894D69C

#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct SceneContext {u16 state;u8 unknown02[2];void *record;};
struct ActorTransaction {u16 delay;u8 ready,unknown03;s16 x,y;void *record,*script,*resource,*child,*overlay;};
struct ActorActionOutput {u8 unknown00[52];u16 action;};
struct SceneDisplayShadow {u16 control;};
extern struct SceneDisplayShadow gSceneDisplay;

extern u32 ReadRecordCoordinates(void*,s16*,s16*) asm("RetailCall_080DBDC8");
extern u32 SetRecordPreparation(void*,u32) asm("RetailCall_080DE3BC");
extern void *StartReadyActorChild(void*,u8*,u32,u32,u32,u32,u32,void*) asm("RetailCall_080DE4B0");
extern void *StartSceneOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080DFD8C");
extern u32 StartCoordinateEffect(const void*,u32,u32,s32,s32,u32) asm("RetailCall_080D7220");
extern void *StartSceneResource(const void*,void*) asm("RetailCall_080D4704");
extern void *StartSceneScript(const void*,void*) asm("RetailCall_080D3E9C");
extern u32 ConfigureSceneScript(void*,u32,u32) asm("RetailCall_080D3F84");
extern struct ActorActionOutput *GetActorActionOutput(void*) asm("RetailCall_080DD350");
extern u32 SetActorSequence(void*,u32) asm("RetailCall_080DE10C");
extern u32 SetActorMode(void*,u32) asm("RetailCall_080DBC18");
extern u32 SetActorAction(void*,u32) asm("RetailCall_080DD720");
extern void *PollSceneScript(void*) asm("RetailCall_080D3F08");
extern void *PollSceneResource(void*) asm("RetailCall_080D4774");
extern u32 SceneLayerMask(u32) asm("RetailCall_080035A8");
extern u32 ActorSequenceDone(void*) asm("RetailCall_080DE1F0");
typedef char WorkSize[(sizeof(struct ActorTransaction)==28)?1:-1];
u32 AdvanceAuthoredActorTransaction(void*,struct SceneContext*,struct ActorTransaction*) asm("RemainingBand43_0011C50C");
u32 AdvanceAuthoredActorTransaction(void *owner,struct SceneContext *context,struct ActorTransaction *work)
{
    s32 state=context->state;
    switch(state) {
    case 0:
        work->record=context->record;
        ReadRecordCoordinates(work->record,&work->x,&work->y);
        SetRecordPreparation(work->record,0);
        /* Native state snapshot is zero on this arm; it supplies the three
         * outgoing zero words without inventing an independent live value. */
        work->child=StartReadyActorChild(work->record,&work->ready,2,3,state,state,state,owner);
        work->overlay=StartSceneOverlay((void*)ADDRESS_083A6CE4,1,4,0,owner);
        break;
    case 256:
        if(!work->ready) break;
        StartCoordinateEffect((void*)ADDRESS_088F469C,1,3,work->x,work->y,0);
        work->resource=StartSceneResource((void*)ADDRESS_0894C7A4,owner);
        work->script=StartSceneScript((void*)ADDRESS_0894D69C,owner);
        ConfigureSceneScript(work->script,8,255);
        work->delay=26;
        context->state++;
        break;
    case 257:
        work->delay--;
        if(work->delay) break;
        GetActorActionOutput(work->record)->action=116;
        SetActorSequence(work->record,36);
        SetActorMode(work->record,0);
        SetActorAction(work->record,4);
        context->state++;
        break;
    case 258:
        work->script=PollSceneScript(work->script);
        if(work->script) break;
        work->resource=PollSceneResource(work->resource);
        if(work->resource) break;
        {
            u32 mask=SceneLayerMask(3);
            u32 control=gSceneDisplay.control;
            control&=~mask;
            gSceneDisplay.control=control;
        }
        if((u8)ActorSequenceDone(work->record)) context->state=2;
        break;
    }
    return 0;
}
