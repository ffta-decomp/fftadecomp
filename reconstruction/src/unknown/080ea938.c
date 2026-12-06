#define ADDRESS_03000940 0x03000940

typedef unsigned char u8;typedef unsigned short u16;typedef signed int s32;typedef unsigned int u32;typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];u16 definition,variant;u8 unknown18[4];};
struct SequenceWork {u16 timer;u8 variant,unknown03;TaskNode *child,*auxiliary,*control;void *owner;TaskNode *opening,*followup,*stage,*fade;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern TaskNode * CreateDefinitionFadeTask(u8,u16,TaskNode *);
extern TaskNode * PollDefinitionFadeTask(TaskNode *);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionControlTask(u8,u8,u8,const void *,TaskNode *);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern void ClearRelatedRecordFlags(void *);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern u32 IsTaskStateTwo(const TaskNode *);
extern void BeginDefinitionControlRelease(TaskNode *);
extern u32 ReadDisplayHighMaskWord(u8);
extern void RemoveCurrentGroupTask(TaskNode *);
extern void RemoveDefinitionControlTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern TaskNode * CreateActionEffectChild(void *,u8,TaskNode *);
extern TaskNode * PollAndReleaseActionEffectChild(TaskNode *);
extern const u8 gOpeningSequence[],gResource[],gAuxiliarySequence[],gControlSequence[],gChildEntry[],gStageSequence[];

typedef char WorkSize[sizeof(struct SequenceWork)==36?1:-1];
s32 AdvanceAuthoredOwnerFlagCountdown(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000EA938");
s32 AdvanceAuthoredOwnerFlagCountdown(TaskNode *input_parent,struct SequenceEvent *input_event,struct SequenceWork *input_work)
{
 TaskNode *parent=input_parent;
 struct SequenceEvent *event=input_event;
 struct SequenceWork *work=input_work;
 register s32 phase __asm__("r1");
 u8 child_event[28];
 __asm__("" : "+r"(parent), "+r"(event), "+r"(work));
 phase=event->phase;__asm__("" : "+r"(phase));
 switch(phase){
 case 0:{
  u16 captured_variant=event->variant;
  void *owner;
  register u32 variant __asm__("r0");
  work->variant=captured_variant;owner=event->owner;work->owner=owner;
  variant=(u8)captured_variant;__asm__("" : "+r"(variant));
  if(variant!=0)break;
  work->opening=CreateDefinitionEffectTask(owner,gOpeningSequence,5,4,(const void *)variant,parent);
  break;
 }
 case 1:FinishDefinitionSequence();break;
 case 256:
  if(work->variant!=0){
   work->opening=PollDefinitionEffectTask(work->opening);if(work->opening!=0)break;
   event->phase=261;
  }else{work->fade=CreateDefinitionFadeTask(1,30,parent);++event->phase;}
  break;
 case 257:{
  register TaskNode *cleared __asm__("r1");
  work->opening=PollDefinitionEffectTask(work->opening);if(work->opening!=0)break;
  cleared=PollDefinitionFadeTask(work->fade);__asm__("" : "+r"(cleared));
  work->fade=cleared;if(cleared!=0)break;
  PlaceDefinitionResource(gResource,1,3,0,(s32)cleared,(u32)cleared);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliarySequence,parent);
  work->control=CreateDefinitionControlTask(3,0,8,gControlSequence,parent);
  /* Original passes untouched independent event storage; payload84 is distinct. */
  work->child=CreateDefinitionTask(gChildEntry,84,child_event,parent);
  work->stage=CreateDefinitionStageTask(gStageSequence,1,4,0,parent);
  work->timer=322;++event->phase;break;
 }
 case 258:
  --work->timer;
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);
  if(work->auxiliary==0)++event->phase;
  break;
 case 259:{
  u32 mask;u16 *shadow;
  register u32 previous __asm__("r1");
  /* Unlike the guarded EA4A0 timer, zero entry wraps and is published here. */
  if(--work->timer!=0)break;
  mask=ReadDisplayHighMaskWord(3);shadow=(u16 *)ADDRESS_03000940;
  previous=*shadow;__asm__("" : "+r"(previous));*shadow=previous&~mask;
  work->fade=CreateDefinitionFadeTask(0,30,parent);
  ClearRelatedRecordFlags(work->owner);
  BeginDefinitionControlRelease(work->control);
  ++event->phase;break;
 }
 case 260:{
  register TaskNode *cleared __asm__("r5");
  cleared=PollDefinitionFadeTask(work->fade);__asm__("" : "+r"(cleared));
  work->fade=cleared;if(cleared!=0)break;
  if(IsTaskStateTwo(work->child)==0)break;
  RemoveCurrentGroupTask(work->child);work->child=cleared;
  RemoveDefinitionControlTask(work->control);
  if((u8)CountDefinitionTargets(work->owner,0)==0)event->phase=2;else ++event->phase;
  break;
 }
 case 261:
  work->followup=CreateActionEffectChild(work->owner,1,parent);++event->phase;break;
 case 262:
  work->followup=PollAndReleaseActionEffectChild(work->followup);if(work->followup==0)event->phase=2;
  break;
 }
 return 0;
}
