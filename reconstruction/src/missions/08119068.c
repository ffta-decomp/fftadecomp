#include "ffta/types.h"
typedef struct TaskNode TaskNode;
struct Ramp {u16 value;s16 remaining,error;u16 step,period,magnitude;};
struct RowEvent {u16 phase,unknown02;void *actor;u8 unknown08[12];s16 definition_id;u16 variant;u8 unknown18[4];};
struct RowWork {u8 variant,unknown01;u16 counter;s16 x,y;u8 completion,unknown09[3];void *actor,*record,*target,*view;TaskNode *opening,*auxiliary,*palettes[3],*motion,*layer,*record_sequence;struct Ramp first_ramp,second_ramp;TaskNode *object,*row_object,*stage;};
struct DisplayShadow {u16 control;u8 unknown02[56];volatile u8 byte58,byte59;u8 unknown60[2];volatile u8 byte62,byte63;u8 unknown64[2];volatile u8 byte66;u8 unknown67;volatile u8 byte68;u8 unknown69[5];volatile u8 byte74;};
typedef char RampSize[sizeof(struct Ramp)==12?1:-1];
typedef char WorkSize[sizeof(struct RowWork)==96?1:-1];
typedef char EventSize[sizeof(struct RowEvent)==28?1:-1];
extern const u8 gOpening[],gRecordPhase[],gRecordSequence[],gBackground[],gAuxiliaryA[],gPaletteA[],gPaletteB[],gPaletteC[],gStageA[],gStageB[],gStageC[],gStageD[],gStageE[],gAuxiliaryB[],gAuxiliaryC[],gOffsetMotion[],gThresholds[],gRowSteps[],gResource[];
extern u16 gPaletteShadow[];
extern struct DisplayShadow gDisplayShadow;
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupDefinitionInputs(void);
extern TaskNode *PollDefinitionEffect(TaskNode *);
extern u32 ReadSceneBlocked(void *);
extern TaskNode *CreateRecordPhaseTask(void *,void **,u32,u32,u8 *,const void *,u32,u32,TaskNode *);
extern void ProjectRecordPosition(const void *,s16 *,s16 *);
extern u32 QueryRecordDirection(void *);
extern void ConfigureBackgroundRecord(const void *,u32,u32,s32,s32,u32);
extern TaskNode *CreateAuxiliaryTask(const void *,TaskNode *);
extern TaskNode *CreatePaletteTask(const void *,TaskNode *);
extern TaskNode *CreateSequenceStage(const void *,u8,u16,u16,TaskNode *);
extern u32 PollPaletteGroup(TaskNode **,u8);
extern TaskNode *PollAuxiliary(TaskNode *);
extern u32 ReadDisplayMaskWord(u8);
extern void SelectRecordFlag(void *,u8);
extern void StopRecordMotion(TaskNode *);
extern TaskNode *CreateRecordSequence(void *,u8,u8 *,const void *,u32,u32,TaskNode *);
extern void *GetTargetRecord(void *,u8);
extern void *ProjectActor(void *,s16 *,s16 *,u16 *);
extern void ApplyRecordValue(void *,u16);
extern void *NextTransferRequest(void);
extern void ConfigureTransferRequest(void *,u32,void *,u32);
extern u32 ReadRecordState(void *);
extern TaskNode *CreateActorLayer(void *,void *,void *,u8,TaskNode *);
extern void LoadSceneResource(const void *,u32,u32,s32,s32,u32,u32);
extern u32 ReadLowDisplayMask(u8);
extern void InitializeRamp(struct Ramp *,u16,u16,u16);
extern void AdvanceRamp(struct Ramp *);
extern u32 IsRampComplete(const struct Ramp *);
extern TaskNode *CreateDefinitionObject(u8,u8,u8,TaskNode *);
extern void SetDefinitionObjectMode(TaskNode *,u8);
extern void ApplyObjectCoordinates(TaskNode *,s32,s32,u32);
extern TaskNode *PollRecordMotion(TaskNode *);
extern TaskNode *PollPalette(TaskNode *);
extern TaskNode *CreateRowObject(u8,u8,TaskNode *);
extern u16 *GetRowBuffer(TaskNode *);
extern u32 ReadRecordFlag20(void *);
extern void *CopyBytes(void *,const void *,u32);
extern void RefreshRowObject(TaskNode *);
extern TaskNode *PollDefinitionObject(TaskNode *);
extern void SetRecordFlag(void *,u8);
extern void RefreshRecordDirection(void *);
extern TaskNode *CreateOffsetMotion(void *,const void *,s32,u32,u32,TaskNode *,u32);
extern u32 PollRecordHandles(void *);
enum AuthoredRowSequencePhase {
    ROW_SEQUENCE_START_OPENING = 0,
    ROW_SEQUENCE_CLEANUP_INPUTS = 1,
    ROW_SEQUENCE_WAIT_OPENING = 256,
    ROW_SEQUENCE_WAIT_RECORD_PHASE = 257,
    ROW_SEQUENCE_WAIT_PALETTE_GROUP = 258,
    ROW_SEQUENCE_WAIT_RECORD_COMPLETION = 259,
    ROW_SEQUENCE_WAIT_TRANSFER_DELAY = 260,
    ROW_SEQUENCE_WAIT_TARGET_STATE_TWO = 261,
    ROW_SEQUENCE_WAIT_RAMP_AND_LAYER = 262,
    ROW_SEQUENCE_ANIMATE_ROWS = 263,
    ROW_SEQUENCE_WAIT_FINAL_AUXILIARY = 264,
    ROW_SEQUENCE_START_OFFSET_MOTION = 265,
    ROW_SEQUENCE_WAIT_OFFSET_MOTION = 266
};

s32 AdvanceAuthoredRecordRowSequence(TaskNode *,struct RowEvent *,struct RowWork *) __asm__("OriginalActionCallback_00119068");
s32 AdvanceAuthoredRecordRowSequence(TaskNode *parent,struct RowEvent *event,struct RowWork *work)
{
 u8 thresholds[2];
 u16 phase=event->phase;
 switch(phase) {
 case ROW_SEQUENCE_START_OPENING: {
  u16 variant=event->variant;void *actor;u8 count;
  work->variant=(u8)variant;actor=event->actor;work->actor=actor;
  count=4;if((u8)variant!=0)count=0;
  work->opening=CreateDefinitionEffectTask(actor,gOpening,count,7,(const s16 *)(u32)phase,parent);break;
 }
 case ROW_SEQUENCE_CLEANUP_INPUTS:CleanupDefinitionInputs();break;
 case ROW_SEQUENCE_WAIT_OPENING: {
  u32 blocked;
  work->opening=PollDefinitionEffect(work->opening);if(work->opening!=0)break;
  blocked=(u8)ReadSceneBlocked(work->actor);
  if(blocked!=0){event->phase=2;break;}
  work->record_sequence=CreateRecordPhaseTask(work->actor,&work->record,84,1,&work->completion,gRecordPhase,2,blocked,parent);
  ProjectRecordPosition(work->record,&work->x,&work->y);
  ++event->phase;break;
 }
 case ROW_SEQUENCE_WAIT_RECORD_PHASE:
  if(work->completion==0)break;
  QueryRecordDirection(work->record);
  ConfigureBackgroundRecord(gBackground,0,2,work->x,work->y,0);
  work->auxiliary=CreateAuxiliaryTask(gAuxiliaryA,parent);
  work->palettes[0]=CreatePaletteTask(gPaletteA,parent);
  work->palettes[1]=CreatePaletteTask(gPaletteB,parent);
  work->stage=CreateSequenceStage(gStageA,1,4,0,parent);
  ++event->phase;break;
 case ROW_SEQUENCE_WAIT_PALETTE_GROUP: {
  TaskNode *remaining;struct DisplayShadow *shadow;u32 mask;
  if((u8)PollPaletteGroup(&work->palettes[0],2)==0)break;
  remaining=PollAuxiliary(work->auxiliary);work->auxiliary=remaining;if(remaining!=0)break;
  shadow=&gDisplayShadow;shadow->byte74=(u8)(u32)remaining;
  mask=ReadDisplayMaskWord(2);shadow->control&=~mask;
  SelectRecordFlag(work->record,0);StopRecordMotion(work->record_sequence);
  work->record_sequence=CreateRecordSequence(work->record,1,&work->completion,gRecordSequence,(u32)remaining,(u32)remaining,parent);
  work->view=GetTargetRecord(work->actor,0);
  work->target=ProjectActor(work->view,&work->x,&work->y,0);
  work->stage=CreateSequenceStage(gStageB,1,4,0,parent);
  ++event->phase;break;
 }
 case ROW_SEQUENCE_WAIT_RECORD_COMPLETION:
  if(work->completion==0)break;
  work->palettes[2]=CreatePaletteTask(gPaletteC,parent);
  work->counter=8;++event->phase;break;
 case ROW_SEQUENCE_WAIT_TRANSFER_DELAY:
  if(--work->counter!=0)break;
  ApplyRecordValue(work->target,8);
  ConfigureTransferRequest(NextTransferRequest(),0x63fa,(void *)0x06005800,1024);
  ++event->phase;break;
 case ROW_SEQUENCE_WAIT_TARGET_STATE_TWO: {
  register u32 bits __asm__("r4");
  struct DisplayShadow *shadow;
  register volatile u8 *byte66 __asm__("r1");
  register u32 store_value __asm__("r0");
  if((s8)ReadRecordState(work->target)!=2)break;
  SelectRecordFlag(work->target,1);
  work->layer=CreateActorLayer(work->target,(void *)0x0600f940,(void *)0x06005000,0,parent);
  LoadSceneResource(gResource,0,2,0,0,0,1);
  gPaletteShadow[97]=0x65c9;
  shadow=&gDisplayShadow;__asm__("" : "+r"(shadow));
  byte66=&shadow->byte66;
  (void)*byte66;
  bits=63;__asm__("" : "+r"(bits));
  store_value=63;
  /* Mixed: exact byte store; its original volatile pre-read remains above. */
  __asm__ __volatile__("strb %1,[%2]" : "=m"(*byte66)
                       : "l"(store_value), "l"(byte66));
  bits&=~ReadLowDisplayMask(2);shadow->byte68=(u8)bits;
  shadow->byte59=0;shadow->byte58=0;shadow->byte63=0;shadow->byte62=255;
  shadow->control|=0x2000;
  InitializeRamp(&work->second_ramp,0,20,25);
  work->object=CreateDefinitionObject(0,0,0,parent);
  SetDefinitionObjectMode(work->object,1);
  work->stage=CreateSequenceStage(gStageC,1,4,0,parent);
  ++event->phase;break;
 }
 case ROW_SEQUENCE_WAIT_RAMP_AND_LAYER: {
  u16 *rows;u16 fill;u8 row;s32 start;
  register u32 row_origin __asm__("r0");struct Ramp *next_ramp;
  AdvanceRamp(&work->second_ramp);
  ApplyObjectCoordinates(work->object,work->x,(s16)(work->y-12),work->second_ramp.value);
  work->layer=PollRecordMotion(work->layer);if(work->layer!=0)break;
  if((u8)IsRampComplete(&work->second_ramp)==0)break;
  work->palettes[2]=PollPalette(work->palettes[2]);if(work->palettes[2]!=0)break;
  work->row_object=CreateRowObject(3,0,parent);rows=GetRowBuffer(work->row_object);
  fill=(u16)(16-(u16)work->x);
  row_origin=(u32)(u16)work->y-48;__asm__("" : "+r"(row_origin));
  row=0;next_ramp=&work->first_ramp;start=(s16)row_origin;
  do {rows[start+row]=fill;++row;}while(row<=56);
  work->auxiliary=CreateAuxiliaryTask(gAuxiliaryB,parent);
  InitializeRamp(next_ramp,0,16,30);
  work->stage=CreateSequenceStage(gStageD,1,4,0,parent);
  ++event->phase;break;
 }
 case ROW_SEQUENCE_ANIMATE_ROWS: {
  u32 selected;u16 *rows;s32 start;u8 row;
  register u32 row_origin __asm__("r0");
  CopyBytes(thresholds,gThresholds,2);
  selected=((u8)ReadRecordFlag20(work->target)!=0);
  AdvanceRamp(&work->first_ramp);
  rows=GetRowBuffer(work->row_object);
  row_origin=(u32)(u16)work->y-48;__asm__("" : "+r"(row_origin));
  row=0;start=(s16)row_origin;
  do {
   u32 subtract=0;
   if(row>=thresholds[selected])subtract=1;
   if(subtract!=0) {
    register u32 byte_offset __asm__("r1")=(u32)(start+row)<<1;
    register u16 *out __asm__("r1");u8 step;u16 value;
    /* Mixed: original shifted-row offset plus actual row-buffer base. */
    __asm__("add %0,%1,%2" : "=l"(out) : "l"(byte_offset), "l"(rows) : "cc");
    step=gRowSteps[work->counter];value=*out;
    *out=value-step;
   } else {
    register u32 byte_offset __asm__("r2")=(u32)(start+row)<<1;
    register u16 *out __asm__("r2");
    register const u8 *delta_address __asm__("r1");
    u16 value;u8 step;
    /* Mixed: keep the original row offset before buffer base operand. */
    __asm__("add %0,%1,%2" : "=l"(out) : "l"(byte_offset), "l"(rows) : "cc");
    delta_address=gRowSteps+work->counter;
    __asm__("" : "+r"(delta_address));
    value=*out;step=*delta_address;
    *out=value+step;
   }
   ++row;
  }while(row<=56);
  ++work->counter;RefreshRowObject(work->row_object);
  work->auxiliary=PollAuxiliary(work->auxiliary);if(work->auxiliary!=0)break;
  {u32 mask=ReadDisplayMaskWord(3);gDisplayShadow.control&=~mask;}
  work->row_object=PollDefinitionObject(work->row_object);if(work->row_object!=0)break;
  SelectRecordFlag(work->record,0);
  work->auxiliary=CreateAuxiliaryTask(gAuxiliaryC,parent);
  ++event->phase;break;
 }
 case ROW_SEQUENCE_WAIT_FINAL_AUXILIARY: {
  struct DisplayShadow *shadow;u32 mask;
  work->auxiliary=PollAuxiliary(work->auxiliary);if(work->auxiliary!=0)break;
  shadow=&gDisplayShadow;shadow->control&=0xdfff;shadow->byte74=0;
  mask=ReadDisplayMaskWord(2);shadow->control&=~mask;
  work->object=PollDefinitionObject(work->object);if(work->object!=0)break;
  ++event->phase;break;
 }
 case ROW_SEQUENCE_START_OFFSET_MOTION:
  SetRecordFlag(work->target,1);RefreshRecordDirection(work->target);
  work->motion=CreateOffsetMotion(work->view,gOffsetMotion,12,0,12,parent,0);
  ++event->phase;break;
 case ROW_SEQUENCE_WAIT_OFFSET_MOTION:
  if((u8)PollRecordHandles(work->record)==0)break;
  work->motion=PollRecordMotion(work->motion);if(work->motion!=0)break;
  event->phase=2;break;
 }
 return 0;
}
