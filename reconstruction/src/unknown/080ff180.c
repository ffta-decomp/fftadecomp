#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef struct TaskNode TaskNode;
struct PositionedEvent {u16 phase,unknown02; void *record; u8 unknown08[12]; u16 definition,variant; u8 unknown18[4];};
struct PositionedWork {
    u8 variant,unknown01[3];
    void *actor,*record;
    TaskNode *initial;
    u8 positioned_output[8];
    TaskNode *positioned,*secondary,*stage;
};
typedef char PositionedEventSize[sizeof(struct PositionedEvent)==28?1:-1];
typedef char PositionedWorkSize[sizeof(struct PositionedWork)==36?1:-1];
extern const u8 PositionedInitialResource[],PositionedTaskResource[],PositionedStageResource[],PositionedSecondaryResource[];
extern TaskNode *CreatePositionedInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupPositionedInputs(void);
extern TaskNode *PollPositionedInitial(TaskNode *);
extern u32 ShouldSkipPositionedSequence(void *);
extern void *GetPositionedActor(void *);
extern void SetPositionedActorMode(void *,u32);
extern void SetPositionedActorOption(void *,u8);
extern void ProjectPositionedActor(void *,s16 *,s16 *);
extern TaskNode *CreatePositionedSequence(int,int,int,u8,u32,void *,const void *,TaskNode *);
extern TaskNode *CreatePositionedStage(const void *,u8,u16,u16,TaskNode *);
extern u32 CountPositionedTargets(void *,u8);
extern TaskNode *PollPositionedSequence(TaskNode *);
extern void *GetPositionedTarget(void *,u8);
extern TaskNode *CreatePositionedSecondary(void *,const void *,u32,u32,u32,TaskNode *,u32);
extern TaskNode *PollPositionedSecondary(TaskNode *);

u32 AdvanceActorPositionedSecondarySequence(TaskNode *,struct PositionedEvent *,struct PositionedWork *)
    __asm__("OriginalActionCallback_000FF180");
u32 AdvanceActorPositionedSecondarySequence(TaskNode *task,struct PositionedEvent *event,struct PositionedWork *work)
{
    switch(event->phase) {
    case 0: {
        u8 count;
        work->variant=event->variant;
        work->record=event->record;
        count=3;
        if(work->variant!=0) count=0;
        work->initial=CreatePositionedInitial(work->record,PositionedInitialResource,count,0,0,task);
        break;
    }
    case 1:
        CleanupPositionedInputs();
        break;
    case 256: {
        s16 x,y;
        work->initial=PollPositionedInitial(work->initial);
        if(work->initial!=0) break;
        if((u8)ShouldSkipPositionedSequence(work->record)!=0) {
            event->phase=2;
            break;
        }
        work->actor=GetPositionedActor(work->record);
        SetPositionedActorMode(work->actor,36);
        SetPositionedActorOption(work->actor,1);
        ProjectPositionedActor(work->actor,&x,&y);
        work->positioned=CreatePositionedSequence(x,y,0,1,2,work->positioned_output,PositionedTaskResource,task);
        work->stage=CreatePositionedStage(PositionedStageResource,1,4,0,task);
        event->phase++;
        break;
    }
    case 257: {
        TaskNode *completed;
        if((u8)CountPositionedTargets(work->record,0)==0) {
            event->phase=2;
            break;
        }
        completed=PollPositionedSequence(work->positioned);
        work->positioned=completed;
        if(completed!=0) break;
        work->secondary=CreatePositionedSecondary(GetPositionedTarget(work->record,0),
                                                  PositionedSecondaryResource,12,0,4,task,(u32)completed);
        event->phase++;
        break;
    }
    case 258:
        work->secondary=PollPositionedSecondary(work->secondary);
        if(work->secondary==0) event->phase=2;
        break;
    }
    return 0;
}



















__asm__(".balign 4,0");
