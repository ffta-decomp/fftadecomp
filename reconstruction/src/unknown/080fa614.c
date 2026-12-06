#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef struct TaskNode TaskNode;
struct TransitionEvent {
    u16 phase,unknown02;
    void *record;
    u8 unknown08[12];
    u16 definition,variant;
    u8 unknown18[4];
};
struct TransitionWork {
    u16 timer;
    u8 unknown02,variant,ready,unknown05[3];
    TaskNode *followup;
    void *actor;
    TaskNode *initial;
    void *record;
    TaskNode *actor_sequence,*stage;
};
typedef char TransitionEventMustBe28[sizeof(struct TransitionEvent)==28?1:-1];
typedef char TransitionWorkMustBe32[sizeof(struct TransitionWork)==32?1:-1];
extern const u8 TransitionInitialResource[];
extern const u8 TransitionSetupResource[];
extern const u8 TransitionReplacementResource[];
extern const u8 TransitionStageResource[];
extern TaskNode *CreateTransitionInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupTransitionInputs(void);
extern TaskNode *PollTransitionInitial(TaskNode *);
extern u32 CountTransitionTargets(void *,u8);
extern TaskNode *CreateTransitionActorSequence(void *,void **,u16,u8,u8 *,const void *,u32,u32,TaskNode *);
extern void SetTransitionActorOption(void *,u8);
extern void DestroyTransitionActorSequence(TaskNode *);
extern TaskNode *ReplaceTransitionActorSequence(void *,u8,u8 *,const void *,u32,u32,TaskNode *);
extern TaskNode *CreateTransitionStage(const void *,u8,u16,u16,TaskNode *);
extern u32 IsTransitionActorFinished(void *);
extern u32 TransitionDefinitionChild(TaskNode *,struct TransitionEvent *,void *);
extern TaskNode *CreateTransitionTask(u32 (*)(TaskNode *,struct TransitionEvent *,void *),u32,struct TransitionEvent *,TaskNode *);
extern TaskNode *PollTransitionFollowup(TaskNode *);

u32 AdvanceActorSequenceTransitionToFollowUp122(TaskNode *,struct TransitionEvent *,struct TransitionWork *)
    __asm__("OriginalActionCallback_000FA614");
u32 AdvanceActorSequenceTransitionToFollowUp122(TaskNode *task,struct TransitionEvent *event,
                                             struct TransitionWork *work)
{
    switch(event->phase) {
    case 0: {
        u8 count;
        work->variant=event->variant;
        work->record=event->record;
        count=4;
        if(work->variant!=0) count=0;
        work->initial=CreateTransitionInitial(work->record,TransitionInitialResource,count,0,0,task);
        break;
    }
    case 1:
        CleanupTransitionInputs();
        break;
    case 256: {
        TaskNode *initial;
        initial=PollTransitionInitial(work->initial);
        work->initial=initial;
        if(initial!=0) break;
        if((u8)CountTransitionTargets(work->record,0)==0) {
            event->phase=2;
            break;
        }
        work->actor_sequence=CreateTransitionActorSequence(work->record,&work->actor,144,1,
                             &work->ready,TransitionSetupResource,(u32)initial,(u32)initial,task);
        work->timer=30;
        event->phase++;
        break;
    }
    case 257: {
        u32 raw_timer,remaining;
        raw_timer=(u32)work->timer-1;
        work->timer=raw_timer;
        remaining=(u16)raw_timer;
        if(remaining!=0) break;
        SetTransitionActorOption(work->actor,0);
        DestroyTransitionActorSequence(work->actor_sequence);
        work->actor_sequence=ReplaceTransitionActorSequence(work->actor,1,&work->ready,
                                       TransitionReplacementResource,remaining,remaining,task);
        work->stage=CreateTransitionStage(TransitionStageResource,1,4,0,task);
        event->phase++;
        break;
    }
    case 258: {
        struct TransitionEvent child_event;
        if((u8)IsTransitionActorFinished(work->actor)==0) break;
        DestroyTransitionActorSequence(work->actor_sequence);
        work->actor_sequence=0;
        child_event.definition=122;
        child_event.variant=1;
        child_event.record=work->record;
        work->followup=CreateTransitionTask(TransitionDefinitionChild,28,&child_event,task);
        event->phase++;
        break;
    }
    case 259:
        work->followup=PollTransitionFollowup(work->followup);
        if(work->followup==0) event->phase=2;
        break;
    }
    return 0;
}

















__asm__(".balign 4,0");
