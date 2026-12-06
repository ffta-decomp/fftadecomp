#define ADDRESS_0839B800 0x0839B800
#define ADDRESS_0839B848 0x0839B848
#define ADDRESS_0839B860 0x0839B860
#define ADDRESS_0839B8BC 0x0839B8BC
#define ADDRESS_0839B8C4 0x0839B8C4
#define ADDRESS_0839B8CC 0x0839B8CC
#define ADDRESS_0839B8D4 0x0839B8D4
#define ADDRESS_088EF6CC 0x088EF6CC
#define ADDRESS_088F58EC 0x088F58EC
#define ADDRESS_0894A07C 0x0894A07C
#define ADDRESS_0894A0B0 0x0894A0B0
#define ADDRESS_0894A0E8 0x0894A0E8
#define ADDRESS_0894AAB0 0x0894AAB0
#define ADDRESS_0894D69C 0x0894D69C

#include "ffta/types.h"
typedef struct TaskNode TaskNode;
struct DescriptorActionEvent {
    u16 phase;
    u8 unknown02[2];
    void *record;
    u8 unknown08[4];
    u32 flags;
    u8 unknown10[4];
    s16 descriptor;
    u16 variant;
    u8 unknown18[4];
};
/* The same aligned halfword has two independently written byte views. */
union DescriptorActionMode {
    u16 word;
    u8 bytes[2];
} __attribute__((packed, aligned(2)));
struct DescriptorActionWork {
    s16 x, y;
    union DescriptorActionMode mode;
    u8 variant;
    s8 last_target;
    u8 delay, unknown09;
    u16 timer_ordinal;
    u8 complete, unknown0D[3];
    void *resource0;
    TaskNode *projected0;
    void *resources1[3];
    TaskNode *projected1, *display_effect, *sequence, *children[4];
    void *actor;
    TaskNode *sequences[2], *motion;
    void *record;
    TaskNode *initial, *actor_sequence, *stage;
};
typedef char DescriptorEventMustBe28[sizeof(struct DescriptorActionEvent)==28?1:-1];
typedef char DescriptorWorkMustBe96[sizeof(struct DescriptorActionWork)==96?1:-1];
typedef char DescriptorModeMustBe2[sizeof(union DescriptorActionMode)==2?1:-1];
extern u16 DescriptorDisplayFlags;
extern TaskNode *CreateDescriptorInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupDescriptorInputs(void);
extern TaskNode *PollDescriptorInitial(TaskNode *);
extern void *GetDescriptorActor(void *);
extern void SetDescriptorActorParameter(void *,u8);
extern TaskNode *CreateDescriptorActorSequence(void *,void *,u8,u8,u32,u32,u32,TaskNode *);
extern TaskNode *CreateDescriptorStage(const void *,u8,u16,u16,TaskNode *);
extern void ProjectDescriptorActor(void *,s16 *,s16 *);
extern u32 CountDescriptorRecordEntries(void *);
extern TaskNode *CreateDescriptorCue(const void *,u32,u32,s32,s32,u32);
extern TaskNode *CreateDescriptorSequence(const void *,TaskNode *);
extern TaskNode *CreateDescriptorTimedSequence(const void *,TaskNode *,u16);
extern TaskNode *CreateDescriptorControlSequence(const void *,TaskNode *);
extern u32 PollDescriptorSequenceArray(TaskNode **,u8);
extern u32 DescriptorDisplayFlagMask(u8);
extern void PositionDescriptorDisplay(u8,u8,u8,s32,s32);
extern TaskNode *CreateDescriptorDisplayEffect(u8,const void *,u16,u8);
extern TaskNode *CreateDescriptorProjected(s32,s32,s32,u32,u32,void *,const void *,TaskNode *);
extern void SetDescriptorActorPhase(void *,u8);
extern TaskNode *PollDescriptorDisplayEffect(TaskNode *,u8);
extern TaskNode *PollDescriptorControlSequence(TaskNode *);
extern TaskNode *CreateDescriptorActorMotion(void *,u8,u16,TaskNode *);
extern TaskNode *PollDescriptorProjected(TaskNode *);
extern u32 AuthorizeDescriptorTargets(void *,u8,u16,TaskNode *);
extern u32 PollDescriptorChildren(TaskNode **,u8);
extern void *GetDescriptorTarget(void *,u8);
extern u32 DescriptorTargetChild(TaskNode *,struct DescriptorActionEvent *,void *);
extern TaskNode *CreateDescriptorTask(u32 (*)(TaskNode *,struct DescriptorActionEvent *,void *),u32,struct DescriptorActionEvent *,TaskNode *);
extern TaskNode *PollDescriptorMotion(TaskNode *);
extern void FinishDescriptorActor(void *,u8);

u32 AdvanceDescriptorActorTargetSequence(TaskNode *,struct DescriptorActionEvent *,struct DescriptorActionWork *)
    __asm__("OriginalActionCallback_000F6520");
u32 AdvanceDescriptorActorTargetSequence(TaskNode *task,struct DescriptorActionEvent *event,
                                       struct DescriptorActionWork *work)
{
    struct DescriptorActionEvent child_event;
    switch(event->phase) {
    case 0: {
        u8 count;
        work->variant=event->variant;
        work->record=event->record;
        work->mode.bytes[0]=0;
        work->mode.bytes[1]=0;
        if(event->descriptor==266) {
            work->mode.bytes[0]=1;
            if((event->flags&2)!=0) work->mode.bytes[1]=1;
        }
        count=6;
        if(work->variant!=0) count=0;
        work->initial=CreateDescriptorInitial(work->record,(const void *)ADDRESS_0839B800,count,0,0,task);
        break;
    }
    case 1:
        CleanupDescriptorInputs();
        break;
    case 256: {
        void *actor;
        u8 flag;
        work->initial=PollDescriptorInitial(work->initial);
        if(work->initial!=0) break;
        actor=GetDescriptorActor(work->record);
        work->actor=actor;
        if(work->mode.bytes[0]==0) {
            SetDescriptorActorParameter(actor,36);
            event->phase=258;
            break;
        }
        flag=work->mode.bytes[1];
        if(flag!=0) {
            SetDescriptorActorParameter(actor,36);
            work->timer_ordinal=60;
        } else {
            SetDescriptorActorParameter(actor,84);
            work->actor_sequence=CreateDescriptorActorSequence(work->actor,&work->complete,2,2,
                                                                 flag,flag,flag,task);
        }
        work->stage=CreateDescriptorStage((const void *)ADDRESS_0839B8BC,1,4,0,task);
        event->phase++;
        break;
    }
    case 257:
        if(work->timer_ordinal!=0) {
            work->timer_ordinal--;
            if(work->timer_ordinal!=0) break;
        }
        if(work->actor_sequence!=0 && work->complete==0) break;
        event->phase++;
        break;
    case 258: {
        u8 variant;
        ProjectDescriptorActor(work->actor,&work->x,&work->y);
        variant=work->variant;
        if(variant!=0) {
            work->last_target=CountDescriptorRecordEntries(work->record)-1;
            work->delay=1;
            event->phase=262;
            break;
        }
        CreateDescriptorCue((const void *)ADDRESS_088F58EC,0,2,work->x,work->y,variant);
        work->sequences[0]=CreateDescriptorSequence((const void *)ADDRESS_0894A07C,task);
        work->sequences[1]=CreateDescriptorSequence((const void *)ADDRESS_0894A0B0,task);
        work->sequence=CreateDescriptorControlSequence((const void *)ADDRESS_0894D69C,task);
        work->stage=CreateDescriptorStage((const void *)ADDRESS_0839B8C4,1,4,0,task);
        event->phase++;
        break;
    }
    case 259:
        if((u8)PollDescriptorSequenceArray(work->sequences,2)==0) break;
        {
            u32 mask;
            mask=DescriptorDisplayFlagMask(2);
            DescriptorDisplayFlags&=~mask;
        }
        PositionDescriptorDisplay(0,2,0,work->x,work->y);
        work->display_effect=CreateDescriptorDisplayEffect(0,(const void *)ADDRESS_088EF6CC,684,7);
        {
            u32 mask;
            register u32 control __asm__("r1");
            mask=DescriptorDisplayFlagMask(2);
            control=DescriptorDisplayFlags;
            /* Original OR consumes the fresh halfword as its working value. */
            __asm__("" : "+r"(control));
            control|=mask;
            DescriptorDisplayFlags=control;
        }
        work->sequences[0]=CreateDescriptorSequence((const void *)ADDRESS_0894A0E8,task);
        work->sequences[1]=CreateDescriptorTimedSequence((const void *)ADDRESS_0894AAB0,task,26);
        work->projected0=CreateDescriptorProjected(work->x,work->y,0,1,1,
                                      &work->resource0,(const void *)ADDRESS_0839B848,task);
        work->stage=CreateDescriptorStage((const void *)ADDRESS_0839B8CC,1,4,0,task);
        if(work->mode.word==1) work->timer_ordinal=16;
        event->phase++;
        break;
    case 260:
        if(work->timer_ordinal!=0) {
            u32 raw_timer;
            u16 timer;
            raw_timer=(u32)work->timer_ordinal-1;
            work->timer_ordinal=raw_timer;
            timer=(u16)raw_timer;
            if(timer==0) {
                SetDescriptorActorPhase(work->actor,0);
                work->actor_sequence=CreateDescriptorActorSequence(work->actor,&work->complete,2,3,
                                                                    timer,timer,timer,task);
            }
        }
        work->display_effect=PollDescriptorDisplayEffect(work->display_effect,0);
        if(work->display_effect!=0) break;
        {
            u32 mask;
            mask=DescriptorDisplayFlagMask(2);
            DescriptorDisplayFlags&=~mask;
        }
        work->sequence=PollDescriptorControlSequence(work->sequence);
        if(work->sequence!=0) break;
        if((u8)PollDescriptorSequenceArray(work->sequences,2)==0) break;
        work->projected1=CreateDescriptorProjected(work->x,work->y,0,1,3,
                                      work->resources1,(const void *)ADDRESS_0839B860,task);
        work->stage=CreateDescriptorStage((const void *)ADDRESS_0839B8D4,1,4,0,task);
        work->motion=CreateDescriptorActorMotion(work->actor,1,30,task);
        event->phase++;
        break;
    case 261:
        work->projected0=PollDescriptorProjected(work->projected0);
        if(work->projected0!=0) break;
        work->projected1=PollDescriptorProjected(work->projected1);
        if(work->projected1!=0) break;
        work->last_target=AuthorizeDescriptorTargets(work->record,0,56,task)-1;
        if(work->last_target<=0) {
            event->phase=263;
            break;
        }
        work->delay=1;
        event->phase++;
        break;
    case 262: {
        TaskNode **children;
        TaskNode *child;
        TaskNode **destination;
        u32 byte_offset;
        children=work->children;
        PollDescriptorChildren(children,4);
        work->delay--;
        if(work->delay!=0) break;
        child_event.descriptor=work->timer_ordinal;
        child_event.record=GetDescriptorTarget(work->record,(u8)work->timer_ordinal);
        child=CreateDescriptorTask(DescriptorTargetChild,20,&child_event,task);
        byte_offset=(u32)work->timer_ordinal<<2;
        destination=(TaskNode **)((u8 *)children+byte_offset);
        *destination=child;
        work->delay=30;
        work->timer_ordinal++;
        if(work->timer_ordinal==work->last_target) event->phase++;
        break;
    }
    case 263:
        work->motion=PollDescriptorMotion(work->motion);
        if(work->motion!=0) break;
        if((u8)PollDescriptorChildren(work->children,4)==0) break;
        FinishDescriptorActor(work->actor,16);
        event->phase=2;
        break;
    }
    return 0;
}
































__asm__(".balign 4,0");
