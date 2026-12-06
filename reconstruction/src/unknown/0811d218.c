#include "ffta/types.h"
struct SceneContext {u16 state;u8 unknown02[2];void *actor;};
struct EffectChannel {u16 value;u8 unknown02[10];};
struct ActorEffectWork {
    u16 timer;s16 x,y;u8 ready,unknown07;
    void *actor,*resource,*positioned,*positioned_output;
    struct EffectChannel channel_a,channel_b;
    void *effect_a,*effect_b,*transition,*overlay;
};
struct DisplayShadow {
    u16 flags;u8 unknown02[56];
    volatile u8 boundary58,boundary59,boundary60,boundary61;
    u8 boundary62;
    volatile u8 boundary63;
    volatile s8 boundary64;
    volatile u8 boundary65,mask66,mask67,mask68;
};
extern struct DisplayShadow gDisplayShadow;
extern const u8 gEffectProgram[],gEffectResource[],gPositionedSequence[],gEffectOverlay[];
extern void ReadActorCoordinates(void*,s16*,s16*) asm("RetailCall_080dbdc8");
extern void SetActorPose(void*,u32) asm("RetailCall_080de10c");
extern void *StartDirectActorTransition(void*,u8*,u32,u32,u32,u32,u32,void*) asm("RetailCall_080de4b0");
extern void StartEffectProgram(const void*,u32,u32,u32,u32,u32) asm("RetailCall_080d7220");
extern void *StartEffectResource(const void*,void*) asm("RetailCall_080d3e9c");
extern void SetEffectResourceRange(void*,u32,u32) asm("RetailCall_080d3f84");
extern void *StartPositionedSequence(s32,s32,s32,u8,u32,void*,const void*,void*) asm("RetailCall_080d6098");
extern void *StartSceneOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080dfd8c");
extern u32 ReadLayerMask(u32) asm("RetailCall_080035d0");
extern void InitEffectChannel(struct EffectChannel*,u32,u32,u32) asm("RetailCall_080e0608");
extern void *CreateActorEffect(u32,u32,u32,void*) asm("RetailCall_080dab84");
extern void SetActorEffectState(void*,u32) asm("RetailCall_080d9ba8");
extern void AdvanceEffectChannel(struct EffectChannel*) asm("RetailCall_080e064c");
extern void AdvanceActorEffect(void*) asm("RetailCall_080dadfc");
extern void PositionActorEffect(void*,s32,s32,u32) asm("RetailCall_080dac40");
extern u8 IsEffectChannelFinished(struct EffectChannel*) asm("RetailCall_080e0690");
extern u32 ReadLayerDisableMask(u32) asm("RetailCall_080035a8");
extern void *PollEffectResource(void*) asm("RetailCall_080d3f08");
extern void *PollPositionedSequence(void*) asm("RetailCall_080d6134");
extern void *PollActorEffect(void*) asm("RetailCall_080d9b64");
extern void CloseEffectResource(void) asm("RetailCall_080d4020");
typedef char WorkSize[(sizeof(struct ActorEffectWork)==64)?1:-1];
typedef char ChannelSize[(sizeof(struct EffectChannel)==12)?1:-1];
typedef char RawDisplayOffset[((u32)&((struct DisplayShadow*)0)->boundary63==63)?1:-1];
u32 AdvanceActorEffectDefinition392(void*,struct SceneContext*,struct ActorEffectWork*) asm("RemainingBand43_0011D218");
u32 AdvanceActorEffectDefinition392(void *owner,struct SceneContext *context,struct ActorEffectWork *work)
{
    s32 state=context->state;
    switch(state) {
    case 0:
        work->actor=context->actor;
        ReadActorCoordinates(work->actor,&work->x,&work->y);
        work->y-=32;
        SetActorPose(work->actor,60);
        work->transition=StartDirectActorTransition(work->actor,&work->ready,3,2,state,state,state,owner);
        work->timer=20;
        break;
    case 256: {
        u32 zero;
        void *resource;
        if(!work->ready) break;
        if(work->timer && --work->timer) break;
        {
            register const u8 *program asm("r0")=gEffectProgram;
            asm("" : "+r"(program));
            zero=0;
            StartEffectProgram(program,1,3,0,zero,zero);
        }
        resource=StartEffectResource(gEffectResource,owner);
        work->resource=resource;
        SetEffectResourceRange(resource,8,255);
        work->positioned=StartPositionedSequence(work->x,work->y,0,0,1,&work->positioned_output,gPositionedSequence,owner);
        work->overlay=StartSceneOverlay(gEffectOverlay,1,4,0,owner);
        gDisplayShadow.mask66=63 & ~ReadLayerMask(3);
        gDisplayShadow.mask67=63;
        gDisplayShadow.mask68=63 & ~ReadLayerMask(3);
        gDisplayShadow.boundary59=zero;
        gDisplayShadow.boundary58=zero;
        gDisplayShadow.boundary63=zero;
        gDisplayShadow.boundary62=255;
        gDisplayShadow.boundary61=zero;
        gDisplayShadow.boundary60=zero;
        gDisplayShadow.boundary65=zero;
        gDisplayShadow.boundary64=-1;
        gDisplayShadow.flags|=0x6000;
        InitEffectChannel(&work->channel_a,24,0,28);
        InitEffectChannel(&work->channel_b,16,0,28);
        work->effect_a=CreateActorEffect(1,0,0,owner);
        work->effect_b=CreateActorEffect(0,0,0,owner);
        SetActorEffectState(work->effect_a,1);
        SetActorEffectState(work->effect_b,1);
        context->state++;
        break;
    }
    case 257: {
        u32 mask;
        AdvanceEffectChannel(&work->channel_a);
        AdvanceEffectChannel(&work->channel_b);
        AdvanceActorEffect(work->effect_a);
        AdvanceActorEffect(work->effect_b);
        PositionActorEffect(work->effect_a,work->x,work->y,work->channel_a.value);
        PositionActorEffect(work->effect_b,work->x,work->y,work->channel_b.value);
        if(!IsEffectChannelFinished(&work->channel_a)) break;
        if(!IsEffectChannelFinished(&work->channel_b)) break;
        mask=ReadLayerDisableMask(3);
        {
            register u32 control asm("r1")=gDisplayShadow.flags & ~mask;
            asm("" : "+r"(control));
            control &=0x9fff;
            gDisplayShadow.flags=control;
        }
        context->state++;
        break;
    }
    case 258:
        work->resource=PollEffectResource(work->resource);
        if(work->resource) break;
        work->positioned=PollPositionedSequence(work->positioned);
        if(work->positioned) break;
        work->effect_a=PollActorEffect(work->effect_a);
        if(work->effect_a) break;
        work->effect_b=PollActorEffect(work->effect_b);
        if(work->effect_b) break;
        CloseEffectResource();
        context->state=2;
        break;
    }
    return 0;
}
