#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
typedef struct TaskNode TaskNode;
struct LayerEvent {u16 phase,unknown02;u32 unknown04;void *record;u8 unknown0c[8];s16 definition_id;u8 unknown16[6];};
struct LayerWork {u16 unknown00;u8 variant,unknown03;s16 x,y;void *record;TaskNode *opening;void *positioned_out;TaskNode *positioned,*auxiliary,*layer,*stage;};
typedef char EventSize[sizeof(struct LayerEvent)==28?1:-1];
typedef char WorkSize[sizeof(struct LayerWork)==36?1:-1];
extern const u8 gOpeningDescriptor[],gFirstAuxiliary[],gSecondAuxiliary[],gStage[];
extern const void *gPositionedSequences[];
extern u16 gDisplayControl;
extern void RefreshRecordDirection(void *);
extern void CleanupDefinitionInputs(void);
extern u32 ReadRecordPhaseStatus(void *);
extern TaskNode *CreateManagedTaskChild(const void *,u8,TaskNode *);
extern TaskNode *PollManagedTaskChild(TaskNode *);
extern TaskNode *StartRecordLayerTask(void *,u32,u32,u32,void *,void *,TaskNode *);
extern TaskNode *PollRecordLayer(TaskNode *);
extern u32 ExtractFirstControlBits(u32);
extern u32 ExtractSecondControlBits(u32);
extern void SetDisplayGroupA(u32,u8);
extern u32 ReadDisplayMaskWord(u8);
extern void ProjectRecordPosition(const void *,s16 *,s16 *);
extern void ComputeRecordCenter(void *,s32,s32,s16 *,s16 *);
extern void SetDisplayGroupB(s32,u8);
extern void SetDisplayGroupC(s32,u8);
extern TaskNode *CreateAuxiliaryTask(const void *,TaskNode *);
extern TaskNode *CreatePositionedTask(s32,s32,s32,u8,u32,void *,const void *,TaskNode *);
extern TaskNode *CreateSequenceStage(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *PollAuxiliary(TaskNode *);
extern void SetRecordFlag(void *,u8);
extern TaskNode *PollPositioned(TaskNode *);

s32 AdvanceAuthoredRecordLayerTransition(TaskNode *,struct LayerEvent *,struct LayerWork *) __asm__("OriginalActionCallback_000E3388");
s32 AdvanceAuthoredRecordLayerTransition(TaskNode *parent,struct LayerEvent *event,struct LayerWork *work)
{
 s16 center_x,center_y;
 u16 phase=event->phase;
 switch(phase) {
 case 0:
  work->variant=(u8)phase;
  if(event->definition_id==357)work->variant=1;
  work->record=event->record;
  RefreshRecordDirection(work->record);break;
 case 1:CleanupDefinitionInputs();break;
 case 256:
  if((u8)ReadRecordPhaseStatus(work->record)==0)break;
  work->opening=CreateManagedTaskChild(gOpeningDescriptor,2,parent);
  ++event->phase;break;
 case 257:
  work->opening=PollManagedTaskChild(work->opening);if(work->opening!=0)break;
  work->layer=StartRecordLayerTask(work->record,0,0,6,(void *)0x0600f9e0,(void *)0x06005000,parent);
  ++event->phase;break;
 case 258: {
  u32 control;
  work->layer=PollRecordLayer(work->layer);if(work->layer!=0)break;
  control=ExtractFirstControlBits(0x06005000);
  control|=ExtractSecondControlBits(0x06008000);
  SetDisplayGroupA((u16)control,3);
  { u32 mask=ReadDisplayMaskWord(3);u16 value=gDisplayControl;value|=mask;gDisplayControl=value; }
  ProjectRecordPosition(work->record,&work->x,&work->y);
  ComputeRecordCenter(work->record,work->x,work->y,&center_x,&center_y);
  SetDisplayGroupB(center_x,3);
  SetDisplayGroupC(center_y,3);
  work->auxiliary=CreateAuxiliaryTask(gFirstAuxiliary,parent);
  if(work->variant==1)
   work->positioned=CreatePositionedTask(work->x,work->y,0,1,1,&work->positioned_out,gPositionedSequences[work->variant],parent);
  work->stage=CreateSequenceStage(gStage,1,4,0,parent);
  ++event->phase;break;
 }
 case 259:
  work->auxiliary=PollAuxiliary(work->auxiliary);if(work->auxiliary!=0)break;
  if(work->variant==0)SetRecordFlag(work->record,0);
  else SetRecordFlag(work->record,1);
  work->auxiliary=CreateAuxiliaryTask(gSecondAuxiliary,parent);
  if(work->variant==0)
   work->positioned=CreatePositionedTask(work->x,work->y,0,1,1,&work->positioned_out,gPositionedSequences[work->variant],parent);
  ++event->phase;break;
 case 260:
  work->positioned=PollPositioned(work->positioned);if(work->positioned!=0)break;
  work->auxiliary=PollAuxiliary(work->auxiliary);if(work->auxiliary!=0)break;
  { u32 mask=ReadDisplayMaskWord(3);gDisplayControl&=~mask; }
  event->phase=2;break;
 }
 return 0;
}
