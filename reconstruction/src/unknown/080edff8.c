#include "ffta/unsigned_types.h"
typedef signed short s16;
struct Task;
struct Event {u16 state;u8 unused2[2];void *record;u8 unused8[12];u16 mode;u8 unused22[6];};
struct Work {u16 timer;s16 x,y;u8 mode,unused7;void *actor,*record;u8 output16[12];struct Task *positioned,*auxiliary,*palette,*record_effect,*sequence;};
typedef char WorkSize[sizeof(struct Work)==48?1:-1];
extern void *ResolveRecordPosition(void*,s16*,s16*,u32);
extern struct Task *CreatePositioned(s16,s16,u16,u8,u16,void*,const void*,struct Task*);
extern void LoadPositionedResource(const void*,u8,u8,s16,s16,u16);
extern struct Task *CreatePalette(const void*,struct Task*);
extern struct Task *CreateAuxiliary(const void*,struct Task*);
extern struct Task *CreateRecordEffect(void*,const void*,u8,u16,u16,struct Task*,u16);
extern struct Task *CreateStage(const void*,u8,u16,u16,struct Task*);
extern struct Task *PollPositioned(struct Task*);
extern struct Task *PollAuxiliary(struct Task*);
extern struct Task *PollPalette(struct Task*);
extern struct Task *PollRecordEffect(struct Task*);
extern const u8 gPositionSequence[],gResource[],gPalette[],gAuxiliary[],gRecordSequence[],gStageSequence[];
u32 AdvanceTargetEffectStages(struct Task*,struct Event*,struct Work*) __asm__("RemainingBand43_000EDFF8");
u32 AdvanceTargetEffectStages(struct Task *task,struct Event *event,struct Work *work)
{
    switch(event->state) {
    case 0:
        work->record=event->record;
        work->mode=event->mode;
        work->actor=ResolveRecordPosition(work->record,&work->x,&work->y,0);
        break;
    case 256: {
        u16 position_mode;
        u16 stage_flags;
        work->positioned=CreatePositioned(work->x,work->y,0,1,3,work->output16,gPositionSequence,task);
        LoadPositionedResource(gResource,0,2,work->x,work->y,0);
        work->palette=CreatePalette(gPalette,task);
        work->auxiliary=CreateAuxiliary(gAuxiliary,task);
        position_mode=(work->mode&1)?2:4;
        work->record_effect=CreateRecordEffect(work->record,gRecordSequence,12,42,position_mode,task,42);
        stage_flags=(work->mode&1)?8:16;
        work->sequence=CreateStage(gStageSequence,1,stage_flags|4,0,task);
        work->timer=12;
        event->state++;
        break;
    }
    case 257:
        work->auxiliary=PollAuxiliary(work->auxiliary);
        if(work->auxiliary==0) {
            work->palette=PollPalette(work->palette);
            if(work->palette==0) {
                work->positioned=PollPositioned(work->positioned);
                if(work->positioned==0)event->state++;
            }
        }
        break;
    case 258:
        work->record_effect=PollRecordEffect(work->record_effect);
        if(work->record_effect==0)event->state=2;
        break;
    }
    return 0;
}
