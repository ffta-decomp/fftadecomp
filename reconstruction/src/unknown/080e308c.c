#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
typedef struct TaskNode TaskNode;
struct RecordSequenceEvent {u16 phase,unknown02;u32 unknown04;void *record;u8 unknown0c[16];};
struct RecordSequenceWork {u16 unknown00,delay;void *record;TaskNode *child;void *positioned_out;u32 unknown10;TaskNode *positioned;u32 unknown18;TaskNode *stage;};
typedef char EventSize[sizeof(struct RecordSequenceEvent)==28?1:-1];
typedef char WorkSize[sizeof(struct RecordSequenceWork)==32?1:-1];
extern const u8 gManagedDescriptor[],gPositionedSequence[],gAuthoredStage[];
extern void CleanupDefinitionInputs(void);
extern TaskNode *CreateManagedTaskChild(const void *,u8,TaskNode *);
extern TaskNode *PollManagedTaskChild(TaskNode *);
extern void ApplyRecordValue(void *,u16);
extern void ProjectRecordPosition(const void *,s16 *,s16 *);
extern TaskNode *CreatePositionedTask(s32,s32,s32,u8,u32,void *,const void *,TaskNode *);
extern TaskNode *CreateSequenceStage(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *PollPositionedTask(TaskNode *);
extern void RestoreActorMotionPresentation(void *);

s32 AdvanceAuthoredRecordPositionedSequence(TaskNode *,struct RecordSequenceEvent *,struct RecordSequenceWork *) __asm__("OriginalActionCallback_000E308C");
s32 AdvanceAuthoredRecordPositionedSequence(TaskNode *parent,struct RecordSequenceEvent *event,struct RecordSequenceWork *work)
{
 s16 x,y;
 switch(event->phase) {
 case 0:work->record=event->record;break;
 case 1:CleanupDefinitionInputs();break;
 case 256:
  work->child=CreateManagedTaskChild(gManagedDescriptor,3,parent);
  ApplyRecordValue(work->record,68);
  work->delay=6;++event->phase;break;
 case 257:
  if(work->delay!=0) {if(--work->delay!=0) break;}
  work->child=PollManagedTaskChild(work->child);if(work->child!=0) break;
  ProjectRecordPosition(work->record,&x,&y);
  work->positioned=CreatePositionedTask(x,y,0,1,2,&work->positioned_out,gPositionedSequence,parent);
  work->stage=CreateSequenceStage(gAuthoredStage,1,4,0,parent);
  ++event->phase;break;
 case 258:
  work->positioned=PollPositionedTask(work->positioned);if(work->positioned!=0) break;
  RestoreActorMotionPresentation(work->record);event->phase=2;break;
 }
 return 0;
}
