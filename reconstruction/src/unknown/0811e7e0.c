#include "ffta/unsigned_types.h"
typedef signed int s32;
struct ActorSequenceContext {u16 state;u8 unknown02[2];void *actor;};
struct ActorActionOutput {u8 unknown00[52];u16 action;};
struct TimedActorSequence {
    u16 timer;u8 unknown02[6];void *actor;
    struct ActorActionOutput *output;void *palette,*overlay;
};
extern const u8 gActionPalette[],gActionOverlay[];
extern struct ActorActionOutput *GetActorActionOutput(void*) asm("RetailCall_080DD350");
extern void RestoreSceneStage(void) asm("RetailCall_080D35D8");
extern void *CreateDefinitionPaletteTask(const void*,void*) asm("RetailCall_080D4704");
extern void *StartSceneOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080DFD8C");
extern void ApplyDefinitionRecordCurrentValue(void*,u16) asm("RetailCall_080DE10C");
extern void *PollAndReleaseDefinitionPalette(void*) asm("RetailCall_080D4774");
typedef char WorkSize[(sizeof(struct TimedActorSequence)==24)?1:-1];
u32 AdvanceTimedActorAction43Sequence(void*,struct ActorSequenceContext*,struct TimedActorSequence*) asm("OriginalSceneDefinitionQuestion_0011E7E0");
u32 AdvanceTimedActorAction43Sequence(void *owner,struct ActorSequenceContext *context,struct TimedActorSequence *work)
{
    s32 state=context->state;
    switch(state) {
    case 0:
        work->actor=context->actor;
        work->output=GetActorActionOutput(work->actor);
        break;
    case 1:
        RestoreSceneStage();
        break;
    case 256:
        work->palette=CreateDefinitionPaletteTask(gActionPalette,owner);
        work->overlay=StartSceneOverlay(gActionOverlay,1,4,0,owner);
        work->timer=10;
        context->state++;
        break;
    case 257:
        if(--work->timer!=0) break;
        work->output->action=43;
        ApplyDefinitionRecordCurrentValue(work->actor,16);
        context->state++;
        break;
    case 258:
        work->palette=PollAndReleaseDefinitionPalette(work->palette);
        if(work->palette) break;
        context->state=2;
        break;
    }
    return 0;
}
