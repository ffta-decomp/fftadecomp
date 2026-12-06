#include "ffta/unsigned_types.h"
struct Task;
struct Event {u16 state;u8 unused2[2];void *record;u8 unused8[12];u16 index,mode;u8 unused24[4];};
/* Slot four aliases the palette handle and is also the native all-busy destination. */
struct Work {u8 count,index,delay,mode;struct Task *prelude,*second,*targets[5];void *action;struct Task *opening;u32 unused40;};
typedef char WorkSize[sizeof(struct Work)==44?1:-1];
extern struct Task *CreateTask(const void*,u32,struct Event*,struct Task*);
extern struct Task *CreateOpening(void*,const void*,u8,u8,u16,struct Task*);
extern struct Task *PollOpening(struct Task*);
extern struct Task *PollTask(struct Task*);
extern struct Task *CreatePalette(const void*,struct Task*);
extern struct Task *PollPalette(struct Task*);
extern u32 CountTargets(void*,u8);
extern void *GetTarget(void*,u8);
extern u32 PollTargets(struct Task**,u8);
extern void RunService(void);
extern const u8 gOpeningDefinition[],gPreludeEntry[],gSecondEntry[],gTargetEntry[],gPaletteDefinition[];
u32 AdvanceActionTargetSequence(struct Task*,struct Event*,struct Work*) __asm__("Battle292_000E54C8");
u32 AdvanceActionTargetSequence(struct Task *parent,struct Event *event,struct Work *work)
{
    switch(event->state) {
    case 0: {
        u8 opening_index;
        void *action;
        work->mode=event->mode;
        action=event->record;
        work->action=action;
        opening_index=5;
        if(work->mode!=0)opening_index=0;
        work->opening=CreateOpening(action,gOpeningDefinition,opening_index,1,0,parent);
        break;
    }
    case 1:RunService();break;
    case 256:
        work->opening=PollOpening(work->opening);
        if(work->opening!=0)break;
        work->delay=1;
        if(work->mode!=0) {
            work->count=CountTargets(work->action,0);
            event->state=259;
        } else {
            struct Event prelude_event;
            work->prelude=CreateTask(gPreludeEntry,116,&prelude_event,parent);
            work->targets[4]=CreatePalette(gPaletteDefinition,parent);
            event->state++;
        }
        break;
    case 257:
        work->prelude=PollTask(work->prelude);
        if(work->prelude==0) {
            struct Event second_event;
            work->second=CreateTask(gSecondEntry,44,&second_event,parent);
            event->state++;
        }
        break;
    case 258:
        work->second=PollTask(work->second);
        if(work->second!=0)break;
        work->targets[4]=PollPalette(work->targets[4]);
        if(work->targets[4]!=0)break;
        work->index=0;
        work->count=CountTargets(work->action,0);
        if(work->count!=0)event->state++;
        else event->state=2;
        break;
    case 259: {
        u8 slot;
        struct Event target_event;
        PollTargets(work->targets,4);
        work->delay--;
        if(work->delay!=0)break;
        slot=0;
        if(work->targets[0]!=0) {
            do {
                slot++;
                if(slot>3)break;
            } while(work->targets[slot]!=0);
        }
        /* Native all-busy behavior selects slot four, aliasing the next word. */
        target_event.index=work->index;
        target_event.record=GetTarget(work->action,work->index);
        work->targets[slot]=CreateTask(gTargetEntry,20,&target_event,parent);
        work->delay=30;
        work->index++;
        if(work->index==work->count)event->state++;
        break;
    }
    case 260:
        if((u8)PollTargets(work->targets,4))event->state=2;
        break;
    }
    return 0;
}
