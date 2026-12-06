#define ADDRESS_0839B664 0x0839B664
#define ADDRESS_0839B6C4 0x0839B6C4
#define ADDRESS_0839B6DC 0x0839B6DC
#define ADDRESS_0839B754 0x0839B754
#define ADDRESS_0839B780 0x0839B780
#define ADDRESS_0839B794 0x0839B794
#define ADDRESS_0839B798 0x0839B798
#define ADDRESS_0839B7A0 0x0839B7A0
#define ADDRESS_0839B7A8 0x0839B7A8
#define ADDRESS_088EF398 0x088EF398
#define ADDRESS_088EF44C 0x088EF44C
#define ADDRESS_089484DC 0x089484DC
#define ADDRESS_0894D90C 0x0894D90C
#define ADDRESS_0894D91C 0x0894D91C

#include "ffta/types.h"
typedef struct TaskNode TaskNode;
struct TwoStageActionEvent {
    u16 phase;
    u8 unknown02[2];
    void *record;
    u8 unknown08[12];
    u16 ordinal, variant;
    u8 unknown18[4];
};
struct TwoStageActionWork {
    s16 x, y;
    u8 unknown04, variant, complete, unknown07;
    s8 last_target;
    u8 delay;
    u16 timer_ordinal;
    void *resources[3];
    TaskNode *projected, *display_effect, *sequence, *children[4];
    void *actor;
    TaskNode *timed_sequence;
    void *record;
    TaskNode *initial, *actor_sequence, *motion, *stage;
};
typedef char TwoStageEventMustBe28[sizeof(struct TwoStageActionEvent)==28?1:-1];
typedef char TwoStageWorkMustBe80[sizeof(struct TwoStageActionWork)==80?1:-1];
extern u16 TwoStageDisplayFlags;
extern TaskNode *CreateTwoStageInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupTwoStageInputs(void);
extern TaskNode *PollTwoStageInitial(TaskNode *);
extern void *GetTwoStageActor(void *);
extern void ProjectTwoStageActor(void *,s16 *,s16 *);
extern u32 CountTwoStageRecordEntries(void *);
extern void SetTwoStageActorParameter(void *,u8);
extern void PositionTwoStageDisplay(u8,u8,u8,s32,s32);
extern TaskNode *CreateTwoStageDisplayEffect(u8,const void *,u16,u8);
extern u32 TwoStageDisplayFlagMask(u8);
extern TaskNode *CreateTwoStageSequence(const void *,TaskNode *);
extern TaskNode *CreateTwoStageProjected(s32,s32,s32,u32,u32,void *,const void *,TaskNode *);
extern TaskNode *CreateTwoStageStage(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *PollTwoStageDisplayEffect(TaskNode *,u8);
extern TaskNode *PollTwoStageSequence(TaskNode *);
extern TaskNode *CreateTwoStageActorSequence(void *,void **,u16,u8,u8 *,const void *,u16,u16,TaskNode *);
extern u32 GetTwoStageActorSelector(void *);
extern void SetTwoStageProjectedOption(TaskNode *,u8);
extern void SetTwoStageSequenceOption(TaskNode *,u8,u8);
extern TaskNode *CreateTwoStageTimedSequence(const void *,TaskNode *,u16);
extern TaskNode *PollTwoStageProjected(TaskNode *);
extern TaskNode *PollTwoStageTimedSequence(TaskNode *);
extern u32 IsTwoStageActorFinished(void *);
extern u32 AuthorizeTwoStageTargets(void *,u8,u16,TaskNode *);
extern u32 PollTwoStageChildren(TaskNode **,u8);
extern void *GetTwoStageTarget(void *,u8);
extern u32 TwoStageTargetChild(TaskNode *,struct TwoStageActionEvent *,void *);
extern TaskNode *CreateTwoStageTask(u32 (*)(TaskNode *,struct TwoStageActionEvent *,void *),u32,struct TwoStageActionEvent *,TaskNode *);
extern TaskNode *CreateTwoStageMotion(void *,const void *,u8,u16,u16,TaskNode *,u16);
extern TaskNode *PollTwoStageMotion(TaskNode *);

u32 AdvanceTwoStageActorTargetSequence(TaskNode *,struct TwoStageActionEvent *,struct TwoStageActionWork *)
    __asm__("OriginalActionCallback_000F6060");
u32 AdvanceTwoStageActorTargetSequence(TaskNode *task,struct TwoStageActionEvent *event,
                                     struct TwoStageActionWork *work)
{
    struct TwoStageActionEvent child_event;
    switch(event->phase) {
    case 0: {
        u8 count;
        work->variant=event->variant;
        work->record=event->record;
        count=8;
        if(work->variant!=0) count=0;
        work->initial=CreateTwoStageInitial(work->record,(const void *)ADDRESS_0839B664,count,0,0,task);
        break;
    }
    case 1:
        CleanupTwoStageInputs();
        break;
    case 256:
        work->initial=PollTwoStageInitial(work->initial);
        if(work->initial!=0) break;
        work->actor=GetTwoStageActor(work->record);
        ProjectTwoStageActor(work->actor,&work->x,&work->y);
        if(work->variant!=0) {
            work->last_target=CountTwoStageRecordEntries(work->record)-1;
            work->delay=1;
            event->phase=261;
            break;
        }
        SetTwoStageActorParameter(work->actor,36);
        PositionTwoStageDisplay(0,2,0,work->x,work->y);
        work->display_effect=CreateTwoStageDisplayEffect(0,(const void *)ADDRESS_088EF398,959,6);
        {
            u32 mask;
            register u32 control __asm__("r1");
            mask=TwoStageDisplayFlagMask(2);
            control=TwoStageDisplayFlags;
            /* Original OR destructively updates this freshly read halfword. */
            __asm__("" : "+r"(control));
            control|=mask;
            TwoStageDisplayFlags=control;
        }
        work->sequence=CreateTwoStageSequence((const void *)ADDRESS_0894D90C,task);
        work->projected=CreateTwoStageProjected(work->x,work->y,0,1,1,
                                    work->resources,(const void *)ADDRESS_0839B6C4,task);
        work->stage=CreateTwoStageStage((const void *)ADDRESS_0839B798,1,4,0,task);
        event->phase++;
        break;
    case 257: {
        TaskNode *sequence;
        work->display_effect=PollTwoStageDisplayEffect(work->display_effect,0);
        if(work->display_effect!=0) break;
        sequence=PollTwoStageSequence(work->sequence);
        work->sequence=sequence;
        if(sequence!=0) break;
        {
            u32 mask;
            mask=TwoStageDisplayFlagMask(2);
            TwoStageDisplayFlags&=~mask;
        }
        /* Both zero arguments are the actual full-width completed handle. */
        work->actor_sequence=CreateTwoStageActorSequence(work->record,&work->actor,148,1,
                                      &work->complete,(const void *)ADDRESS_0839B794,
                                      (u32)sequence,(u32)sequence,task);
        event->phase++;
        break;
    }
    case 258:
        if(work->complete==0) break;
        work->projected=CreateTwoStageProjected(work->x,work->y,0,1,3,
                                    work->resources,(const void *)ADDRESS_0839B6DC,task);
        if((s8)GetTwoStageActorSelector(work->actor)>1)
            SetTwoStageProjectedOption(work->projected,1);
        work->timer_ordinal=4;
        event->phase++;
        break;
    case 259:
        work->timer_ordinal--;
        if(work->timer_ordinal!=0) break;
        PositionTwoStageDisplay(1,3,0,work->x,work->y);
        work->display_effect=CreateTwoStageDisplayEffect(1,(const void *)ADDRESS_088EF44C,861,7);
        {
            u32 mask;
            register u32 control __asm__("r1");
            mask=TwoStageDisplayFlagMask(3);
            control=TwoStageDisplayFlags;
            /* Original OR destructively updates this freshly read halfword. */
            __asm__("" : "+r"(control));
            control|=mask;
            TwoStageDisplayFlags=control;
        }
        work->sequence=CreateTwoStageSequence((const void *)ADDRESS_0894D91C,task);
        SetTwoStageSequenceOption(work->sequence,8,255);
        work->timed_sequence=CreateTwoStageTimedSequence((const void *)ADDRESS_089484DC,task,30);
        work->stage=CreateTwoStageStage((const void *)ADDRESS_0839B7A0,1,4,0,task);
        event->phase++;
        break;
    case 260:
        work->projected=PollTwoStageProjected(work->projected);
        if(work->projected!=0) break;
        work->display_effect=PollTwoStageDisplayEffect(work->display_effect,1);
        if(work->display_effect!=0) break;
        work->sequence=PollTwoStageSequence(work->sequence);
        if(work->sequence!=0) break;
        {
            u32 mask;
            mask=TwoStageDisplayFlagMask(3);
            TwoStageDisplayFlags&=~mask;
        }
        work->timed_sequence=PollTwoStageTimedSequence(work->timed_sequence);
        if(work->timed_sequence!=0) break;
        if((u8)IsTwoStageActorFinished(work->actor)==0) break;
        work->last_target=AuthorizeTwoStageTargets(work->record,0,56,task)-1;
        if(work->last_target<=0) {
            event->phase=262;
            break;
        }
        work->delay=1;
        event->phase++;
        break;
    case 261: {
        TaskNode **children;
        TaskNode *child;
        TaskNode **destination;
        u32 byte_offset;
        children=work->children;
        PollTwoStageChildren(children,4);
        work->delay--;
        if(work->delay!=0) break;
        child_event.ordinal=work->timer_ordinal;
        child_event.record=GetTwoStageTarget(work->record,(u8)work->timer_ordinal);
        child=CreateTwoStageTask(TwoStageTargetChild,36,&child_event,task);
        byte_offset=(u32)work->timer_ordinal<<2;
        destination=(TaskNode **)((u8 *)children+byte_offset);
        *destination=child;
        work->delay=30;
        work->timer_ordinal++;
        if(work->timer_ordinal==work->last_target) event->phase++;
        break;
    }
    case 262:
        if((u8)PollTwoStageChildren(work->children,4)!=0) event->phase++;
        break;
    case 263: {
        void *target;
        work->projected=CreateTwoStageProjected(work->x,work->y,0,1,1,
                                    work->resources,(const void *)ADDRESS_0839B754,task);
        work->stage=CreateTwoStageStage((const void *)ADDRESS_0839B7A8,1,4,0,task);
        target=GetTwoStageTarget(work->record,(u8)work->last_target);
        work->motion=CreateTwoStageMotion(target,(const void *)ADDRESS_0839B780,12,40,16,task,40);
        event->phase++;
        break;
    }
    case 264:
        work->projected=PollTwoStageProjected(work->projected);
        if(work->projected!=0) break;
        work->motion=PollTwoStageMotion(work->motion);
        if(work->motion!=0) break;
        event->phase=2;
        break;
    }
    return 0;
}
































__asm__(".balign 4,0");
