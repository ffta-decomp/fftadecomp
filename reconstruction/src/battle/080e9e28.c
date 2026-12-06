typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;typedef struct TaskNode TaskNode;
struct PaletteMotionEvent {u16 phase,unknown02;void *record;u8 unknown08[12];s16 definition;u16 variant;u8 unknown18[4];};
struct AffineChildEvent {u32 unknown00;void *record;u8 unknown08[12];u16 effect_variant,unknown16;u8 unknown18[4];};
struct PaletteMotionWork {u8 effect_variant,delay,variant,record_flag7;u32 unknown04;s16 x,y;TaskNode *affine_child;void *positioned_object;u32 unknown14;TaskNode *positioned_task;void *extra_positioned_object;TaskNode *extra_positioned_task,*transition_palette_task,*persistent_palette_task,*flagged_palette_task,*auxiliary_task,*record_motion_task,*opening_task;void *definition_record;TaskNode *stage_task;};
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode *PollDefinitionEffectTask(TaskNode *);
extern void *FillSequenceBytes(void *,s32,u32);
extern u32 CountDefinitionTargets(void *,u16);
extern void *GetDefinitionTargetRecord(void *,u32);
extern void *ReadOptionalDefinitionObjectCell(const void *);
extern void ProjectDefinitionRecordPosition(const void *,s16 *,s16 *);
extern TaskNode *CreatePositionedDefinitionTask(s32,s32,s32,u8,u32,void *,const void *,TaskNode *);
extern TaskNode *CreateDefinitionRecordMotion(void *,const void *,u8,u16,u16,TaskNode *,u16);
struct AffineChildWork;
typedef s32 (*AffineChildCallback)(TaskNode *, struct AffineChildEvent *, struct AffineChildWork *);
extern s32 StepDefinitionAffineScaleChild(TaskNode *,struct AffineChildEvent *,struct AffineChildWork *) __asm__("func_080E9BDC");
extern TaskNode *CreateDefinitionTask(AffineChildCallback,u16,const void *,TaskNode *);
extern u32 TestDefinitionRecordFlag7(const void *) __asm__("TestEquipmentRecordFlag7");
extern TaskNode *CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern TaskNode *CreateDefinitionPaletteTask(const void *,TaskNode *);
extern void SetDefinitionPaletteTaskFlag0001(TaskNode *,u8) __asm__("SetDefinitionPaletteOption");
extern TaskNode *CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern TaskNode *PollDefinitionAuxiliary(TaskNode *);
extern TaskNode *PollDefinitionPalette(TaskNode *);
extern void ReleasePositionedDefinitionTask(TaskNode *);
extern void RemoveCurrentGroupTask(TaskNode *);
extern u32 ReadDefinitionObjectSortKey(void *) __asm__("ReadDefinitionObjectOrderState");
extern void SetDefinitionObjectSortKey(void *,s16);
extern void ReleaseDefinitionPalette(TaskNode *);
extern TaskNode *PollAndReleasePositionedDefinitionTask(TaskNode *);
extern TaskNode *PollAndReleaseDefinitionMotion(TaskNode *);
extern TaskNode *PollAndReleaseDefinitionChild(TaskNode *);
extern const u8 gOpeningSequence[],gPalette0Normal[],gPalette0Kind2[],gPalette1[],gAuxiliary0[],gPaletteTransition[],gAuxiliary1[],gExtraSequence[];
extern const u8 *const gPositionSequences0[];
extern const u8 *const gPositionSequences1[];
extern const u8 *const gFlaggedPaletteSequences[];
extern const u8 gMotionSequences[][20],gStageSequences[][8];

typedef char WorkSize[sizeof(struct PaletteMotionWork)==68?1:-1];
typedef char ChildSize[sizeof(struct AffineChildEvent)==28?1:-1];
/* The original three-byte offset array and integer-address reads are retained.
 * Both object slots are OUT cells; the stage task is not polled by this parent.
 * Callback/helper declarations retain this caller's original widths. */
enum {
 PALETTE_MOTION_INITIALIZE = 0,
 PALETTE_MOTION_TEARDOWN = 1,
 PALETTE_MOTION_COMPLETE = 2,
 PALETTE_MOTION_CREATE_POSITION_AND_AFFINE = 256,
 PALETTE_MOTION_WAIT_INITIAL_DELAY = 257,
 PALETTE_MOTION_WAIT_PALETTE_TRANSITION = 258,
 PALETTE_MOTION_REPLACE_POSITION_AND_REMOVE_AFFINE = 259,
 PALETTE_MOTION_WAIT_EXTRA_POSITION_DELAY = 260,
 PALETTE_MOTION_POLL_COMPLETION = 261
};
s32 StepPaletteMotionAndAffineEffect(TaskNode *,struct PaletteMotionEvent *,
 struct PaletteMotionWork *) __asm__("OriginalActionCallback_000E9E28");
s32 StepPaletteMotionAndAffineEffect(TaskNode *parent,struct PaletteMotionEvent *event,struct PaletteMotionWork *work)
{
 s32 phase;
 struct AffineChildEvent affine_child;
 s8 position_offsets[3];

 phase=event->phase;
 switch(phase) {
 case PALETTE_MOTION_INITIALIZE: {
  u32 raw_definition;
  s32 definition;
  u32 count;u16 variant;void *definition_record;
  /* Distinct original unsigned snapshot, signed predicate, and branch-local working copy. */
  raw_definition=(u16)event->definition;
  definition=event->definition;
  if(definition==84)work->effect_variant=2;
  else {
   u32 working =raw_definition;
   work->effect_variant=working-39;
  }
  variant=event->variant;work->variant=variant;
  definition_record=event->record;work->definition_record=definition_record;
  count=3;if((u8)variant!=0)count=0;
  work->opening_task=CreateDefinitionEffectTask(definition_record,gOpeningSequence,count,1,0,parent);
  break;
 }
 case PALETTE_MOTION_TEARDOWN:FinishDefinitionSequence();break;
 case PALETTE_MOTION_CREATE_POSITION_AND_AFFINE: {
  s8 *fill=position_offsets;
  u32 offsets_base =(u32)fill;
  TaskNode *opening_task;
  u32 opening_snapshot;
  void *record;u32 effect_variant,motion_index,stage_index,flag;s32 motion_parameter,x,y;

  FillSequenceBytes(fill,0,3);
  opening_task=PollDefinitionEffectTask(work->opening_task);
  opening_snapshot=(u32)opening_task;
  work->opening_task=opening_task;if(opening_task!=0)break;
  if((u8)CountDefinitionTargets(work->definition_record,0)==0){event->phase=PALETTE_MOTION_COMPLETE;break;}
  record=GetDefinitionTargetRecord(work->definition_record,0);
  ProjectDefinitionRecordPosition(ReadOptionalDefinitionObjectCell(record),&work->x,&work->y);
  x=work->x;y=(s16)((s8)*(u8 *)(offsets_base+work->effect_variant)+(u16)work->y);
  work->positioned_task=CreatePositionedDefinitionTask(x,y,0,1,2,&work->positioned_object,gPositionSequences0[work->effect_variant],parent);
  motion_parameter=220;effect_variant=work->effect_variant;if(effect_variant==1)motion_parameter+=68;
  motion_index=0;if(effect_variant==2)motion_index=1;
  work->record_motion_task=CreateDefinitionRecordMotion(record,gMotionSequences[motion_index],12,motion_parameter,4,parent,120);
  affine_child.effect_variant=work->effect_variant;if(work->effect_variant==2)affine_child.effect_variant=opening_snapshot;
  affine_child.record=record;
  work->affine_child=CreateDefinitionTask(StepDefinitionAffineScaleChild,80,&affine_child,parent);
  flag=TestDefinitionRecordFlag7(record);work->record_flag7=flag;
  stage_index=work->effect_variant;if(stage_index==2)stage_index=0;
  if((u8)flag==0)stage_index=2;
  work->stage_task=CreateDefinitionStageTask(gStageSequences[stage_index],1,4,0,parent);
  work->delay=20;++event->phase;
  break;
 }
 case PALETTE_MOTION_WAIT_INITIAL_DELAY: {
  if(--work->delay!=0)break;
  /* Each native arm defines the actual first argument after its condition. */
  if(work->effect_variant!=2)
   work->transition_palette_task=CreateDefinitionPaletteTask(gPalette0Normal,parent);
  else
   work->transition_palette_task=CreateDefinitionPaletteTask(gPalette0Kind2,parent);
  work->persistent_palette_task=CreateDefinitionPaletteTask(gPalette1,parent);
  SetDefinitionPaletteTaskFlag0001(work->persistent_palette_task,1);
  work->auxiliary_task=CreateDefinitionAuxiliaryTask(gAuxiliary0,parent);
  work->delay=160;if(work->effect_variant==1)work->delay=228;
  if(work->record_flag7==0)work->delay=60;
  ++event->phase;break;
 }
 case PALETTE_MOTION_WAIT_PALETTE_TRANSITION:
  work->auxiliary_task=PollDefinitionAuxiliary(work->auxiliary_task);
  work->transition_palette_task=PollDefinitionPalette(work->transition_palette_task);
  if(--work->delay!=0)break;
  work->transition_palette_task=CreateDefinitionPaletteTask(gPaletteTransition,parent);
  if(work->record_flag7!=0)work->flagged_palette_task=CreateDefinitionPaletteTask(gFlaggedPaletteSequences[work->effect_variant],parent);
  work->auxiliary_task=CreateDefinitionAuxiliaryTask(gAuxiliary1,parent);
  work->delay=10;++event->phase;break;
 case PALETTE_MOTION_REPLACE_POSITION_AND_REMOVE_AFFINE: {
  u32 offsets_address =(u32)position_offsets;
  u32 offsets_base;
  TaskNode *cleared;
  s32 x,y;

  offsets_base=offsets_address;
  FillSequenceBytes((void *)offsets_base,0,3);
  if(work->delay!=0 && --work->delay!=0)break;
  work->auxiliary_task=PollDefinitionAuxiliary(work->auxiliary_task);if(work->auxiliary_task!=0)break;
  work->transition_palette_task=PollDefinitionPalette(work->transition_palette_task);if(work->transition_palette_task!=0)break;
  cleared=PollDefinitionPalette(work->flagged_palette_task);
  work->flagged_palette_task=cleared;if(cleared!=0)break;
  ReleasePositionedDefinitionTask(work->positioned_task);work->positioned_task=cleared;
  x=work->x;
  y=(s16)((s8)*(u8 *)(offsets_base+work->effect_variant)+(u16)work->y);
  work->positioned_task=CreatePositionedDefinitionTask(x,y,0,1,1,&work->positioned_object,gPositionSequences1[work->effect_variant],parent);
  RemoveCurrentGroupTask(work->affine_child);work->affine_child=cleared;
  work->delay=10;++event->phase;break;
 }
 case PALETTE_MOTION_WAIT_EXTRA_POSITION_DELAY:
  if(--work->delay!=0)break;
  if(work->record_flag7!=0)work->extra_positioned_task=CreatePositionedDefinitionTask(work->x,work->y,0,1,1,&work->extra_positioned_object,gExtraSequence,parent);
  ++event->phase;break;
 case PALETTE_MOTION_POLL_COMPLETION:
  if((u16)ReadDefinitionObjectSortKey(work->extra_positioned_object)==0)SetDefinitionObjectSortKey(work->extra_positioned_object,-1);
  if(work->persistent_palette_task!=0){ReleaseDefinitionPalette(work->persistent_palette_task);work->persistent_palette_task=0;}
  work->positioned_task=PollAndReleasePositionedDefinitionTask(work->positioned_task);if(work->positioned_task!=0)break;
  work->extra_positioned_task=PollAndReleasePositionedDefinitionTask(work->extra_positioned_task);if(work->extra_positioned_task!=0)break;
  work->record_motion_task=PollAndReleaseDefinitionMotion(work->record_motion_task);if(work->record_motion_task!=0)break;
  work->affine_child=PollAndReleaseDefinitionChild(work->affine_child);if(work->affine_child!=0)break;
  event->phase=PALETTE_MOTION_COMPLETE;break;
 }
 return 0;
}
