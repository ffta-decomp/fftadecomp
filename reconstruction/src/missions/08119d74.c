#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
typedef struct TaskNode TaskNode;
typedef void (*TaskCallback)(TaskNode *,u16 *,void *);
struct OffsetQueueEvent {u16 phase,unknown02;void *actor;u8 unknown08[12];s16 definition_id;u16 variant;u8 unknown18[4];};
struct SequenceRamp {u16 value;s16 remaining,error;u16 step,period,magnitude;};
struct OffsetQueueWork {
 u8 variant,count,cursor_or_delay,repeat_delay;
 TaskNode *children[5];
 void *resource;TaskNode *auxiliary,*palettes[2],*opening;void *actor;
 TaskNode *objects[2];struct SequenceRamp ramp;TaskNode *sequence;
};
struct TargetOffsetEvent {u32 unknown00;void *target;u8 unknown08[12];u16 ordinal,unknown16,unknown18,unknown1a;};
struct OffsetPair {u8 first,second;};
struct OffsetTable {u8 count_low,count_high;struct OffsetPair entries[1];};
struct ObjectFieldPair {volatile u8 low,high;} __attribute__((packed));
typedef char ObjectPairSize[sizeof(struct ObjectFieldPair)==2?1:-1];
struct OffsetDisplayShadow {
 u16 control;u8 unknown02[56];
 volatile u8 byte58,byte59,byte60,byte61,byte62,byte63,byte64,byte65,byte66,byte67,byte68;
};
typedef char WorkSize[sizeof(struct OffsetQueueWork)==72?1:-1];
typedef char EventSize[sizeof(struct OffsetQueueEvent)==28?1:-1];
typedef char ChildSize[sizeof(struct TargetOffsetEvent)==28?1:-1];
extern const u8 gOpening[],gResource[],gCoordinateResource[],gAuxiliary[],gPaletteA[],gPaletteB[],gStage[];
extern const u8 gOffsetsA[],gOffsetsB[];
extern struct OffsetDisplayShadow gDisplayShadow;
extern TaskNode *CreateDefinitionEffectTask(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupDefinitionInputs(void);
extern TaskNode *PollDefinitionEffect(TaskNode *);
extern u32 QueryDefinitionTargets(void *,u16,u16,TaskNode *);
extern void ConfigureResourceCoordinates(u8,u8,u16,s16,s16);
extern void *CreateResource(u8,const void *,u16,u8);
extern u32 ReadDisplayMask(u8);
extern void LoadCoordinateResource(const void *,u8,u8,s32,s32,u32);
extern TaskNode *CreateAuxiliary(const void *,TaskNode *);
extern TaskNode *CreatePaletteSequence(const void *,TaskNode *);
extern TaskNode *CreateDefinitionObject(u8,u8,u8,TaskNode *);
extern u32 ReadLowDisplayMask(u8);
extern struct ObjectFieldPair *GetDefinitionObjectData(TaskNode *);
extern void UpdateDefinitionObject(TaskNode *);
extern TaskNode *CreateSequenceStage(const void *,u8,u16,u16,TaskNode *);
extern void InitializeRamp(struct SequenceRamp *,u16,u16,u16);
extern void AdvanceRamp(struct SequenceRamp *);
extern void UpdateCoordinateResource(const void *,u8,s32,s32);
extern u32 QueryDefinitionTargetAvailability(void *,u16);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void *GetDefinitionTarget(void *,u8);
extern TaskNode *CreateOppositePhaseChild(TaskCallback,u16,const void *,TaskNode *);
extern void RunAuthoredTargetOffsetChild(TaskNode *,u16 *,void *);
extern TaskNode *PollAuxiliary(TaskNode *);
extern void *PollResource(void *,u8);
extern u32 PollPaletteArray(TaskNode **,u32);
extern TaskNode *PollDefinitionObject(TaskNode *);
s32 AdvanceAuthoredTargetOffsetQueue(TaskNode *,struct OffsetQueueEvent *,struct OffsetQueueWork *) __asm__("OriginalActionCallback_00119D74");
s32 AdvanceAuthoredTargetOffsetQueue(TaskNode *input_parent,struct OffsetQueueEvent *input_event,struct OffsetQueueWork *input_work)
{
 register TaskNode *parent __asm__("r9");
 struct OffsetQueueEvent *event;
 struct OffsetQueueWork *work;
 register TaskNode *entry_parent __asm__("r0")=input_parent;
 register struct OffsetQueueEvent *entry_event __asm__("r1")=input_event;
 register struct OffsetQueueWork *entry_work __asm__("r2")=input_work;
 register u32 phase __asm__("r3");
 /* Retain the real incoming pointer only through its phase read.
    The event/work roots keep their existing ordinary body lifetimes. */
 parent=entry_parent;
 event=entry_event;
 work=entry_work;
 phase=entry_event->phase;
 /* The actual LDRH defines a full zero-extended word; signed switch retains
    original BGT ordering over its actual 0..65535 domain. */
 switch((s32)phase) {
 case 0: {
  u16 variant=event->variant;void *actor;u8 count;
  work->variant=(u8)variant;actor=event->actor;work->actor=actor;count=5;
  if((u8)variant!=0) count=0;
  work->opening=CreateDefinitionEffectTask(actor,gOpening,count,1,(const s16 *)(u32)phase,parent);break;
 }
 case 1: CleanupDefinitionInputs();break;
 case 256: {
  u32 variant,y,mask,control,zero;
  TaskNode **objects;
  register struct ObjectFieldPair *data __asm__("r12");
  register const u8 *table __asm__("r5");
  u16 index;
  register u32 table_count __asm__("r0");
  register u32 count_low __asm__("r1");
  register u32 loop_work __asm__("r6");
  struct SequenceRamp *ramp;
  work->opening=PollDefinitionEffect(work->opening);if(work->opening!=0) break;
  variant=work->variant;
  if(variant!=0) {
   work->repeat_delay=1;
   work->count=(u8)QueryDefinitionTargets(work->actor,0,60,parent);
   if(work->count==0) {
    register u32 next_phase __asm__("r0")=259;
    __asm__("" : "+r"(next_phase));event->phase=next_phase;
   } else event->phase=258;
   break;
  }
  y=32;
  ConfigureResourceCoordinates(0,2,0,120,y);
  work->resource=CreateResource(0,gResource,1002,7);
  mask=ReadDisplayMask(2);control=gDisplayShadow.control;control|=mask;
  zero=0;gDisplayShadow.control=control;
  LoadCoordinateResource(gCoordinateResource,1,3,0,y,variant);
  work->auxiliary=CreateAuxiliary(gAuxiliary,parent);
  work->palettes[0]=CreatePaletteSequence(gPaletteA,parent);
  work->palettes[1]=CreatePaletteSequence(gPaletteB,parent);
  objects=work->objects;
  work->objects[0]=CreateDefinitionObject(1,0,0,parent);
  objects[1]=CreateDefinitionObject(0,0,0,parent);
  gDisplayShadow.byte59=zero;
  gDisplayShadow.byte58=zero;
  gDisplayShadow.byte63=zero;
  gDisplayShadow.byte62=160;
  gDisplayShadow.byte61=zero;
  gDisplayShadow.byte60=zero;
  gDisplayShadow.byte65=zero;
  gDisplayShadow.byte64=160;
  gDisplayShadow.byte66=63&~ReadLowDisplayMask(2);
  gDisplayShadow.byte67=63&~ReadLowDisplayMask(2);
  gDisplayShadow.byte68=63&~ReadLowDisplayMask(3);
  gDisplayShadow.control|=0x6000;
  table=gOffsetsA;
  data=GetDefinitionObjectData(work->objects[0]);__asm__("" : "+r"(data));
  index=0;
  count_low=table[0];table_count=table[1];
  __asm__("" : "+r"(count_low), "+r"(table_count));
  table_count=(table_count<<8)|count_low;__asm__("" : "+r"(table_count));
  ramp=&work->ramp;
  if((u32)index<table_count) {
   loop_work=88;__asm__("" : "+r"(loop_work));
   do {
   register u32 field_work __asm__("r1")=index+32;
   struct ObjectFieldPair *field;
   register u32 source_offset __asm__("r3");
   register const u8 *source_address __asm__("r0");
   __asm__("" : "+r"(field_work));
   field_work<<=1;field_work+=(u32)data;__asm__("" : "+r"(field_work));
   field=(struct ObjectFieldPair *)field_work;
   source_offset=(u32)index<<1;__asm__("" : "+r"(source_offset));
   __asm__("" : "+r"(table));
   source_address=table+2;__asm__("" : "+r"(source_address));
   source_address+=source_offset;
   field->high=*source_address+loop_work;
   source_address=table+3;__asm__("" : "+r"(source_address));
   source_address+=source_offset;
   field->low=*source_address+loop_work;
   ++index;
   count_low=table[0];table_count=table[1];
  __asm__("" : "+r"(count_low), "+r"(table_count));
  table_count=(table_count<<8)|count_low;__asm__("" : "+r"(table_count));
   } while((u32)index<table_count);
  }
  table=gOffsetsB;
  data=GetDefinitionObjectData(objects[1]);__asm__("" : "+r"(data));
  index=0;
  count_low=table[0];table_count=table[1];
  __asm__("" : "+r"(count_low), "+r"(table_count));
  table_count=(table_count<<8)|count_low;__asm__("" : "+r"(table_count));
  if((u32)index<table_count) {
   loop_work=32;__asm__("" : "+r"(loop_work));
   do {
   register u32 field_work __asm__("r1")=index+loop_work;
   struct ObjectFieldPair *field;
   register u32 source_offset __asm__("r3");
   register const u8 *source_address __asm__("r0");
   __asm__("" : "+r"(field_work));
   field_work<<=1;field_work+=(u32)data;__asm__("" : "+r"(field_work));
   field=(struct ObjectFieldPair *)field_work;
   source_offset=(u32)index<<1;__asm__("" : "+r"(source_offset));
   __asm__("" : "+r"(table));
   source_address=table+2;__asm__("" : "+r"(source_address));
   source_address+=source_offset;
   field->high=*source_address+120;
   source_address=table+3;__asm__("" : "+r"(source_address));
   source_address+=source_offset;
   field->low=*source_address+120;
   ++index;
   count_low=table[0];table_count=table[1];
  __asm__("" : "+r"(count_low), "+r"(table_count));
  table_count=(table_count<<8)|count_low;__asm__("" : "+r"(table_count));
   } while((u32)index<table_count);
  }
  UpdateDefinitionObject(objects[0]);UpdateDefinitionObject(objects[1]);
  work->sequence=CreateSequenceStage(gStage,1,4,0,parent);
  InitializeRamp(ramp,0,30,90);
  work->cursor_or_delay=60;++event->phase;break;
 }
 case 257:
  AdvanceRamp(&work->ramp);
  UpdateCoordinateResource(gCoordinateResource,3,(s16)(0-work->ramp.value),32);
  --work->cursor_or_delay;
  if(work->cursor_or_delay!=0) break;
  work->count=(u8)QueryDefinitionTargetAvailability(work->actor,0);
  if(work->count==0) {event->phase=259;break;}
  work->repeat_delay=1;++event->phase;break;
 case 258: {
  struct TargetOffsetEvent data;
  TaskNode **children;
  TaskNode *child;
  AdvanceRamp(&work->ramp);
  UpdateCoordinateResource(gCoordinateResource,3,(s16)(0-work->ramp.value),32);
  children=work->children;PollDefinitionTaskArray(children,5);
  --work->repeat_delay;
  if(work->repeat_delay!=0) break;
  data.ordinal=work->cursor_or_delay;
  data.target=GetDefinitionTarget(work->actor,work->cursor_or_delay);
  child=CreateOppositePhaseChild(RunAuthoredTargetOffsetChild,32,&data,parent);
  work->children[work->cursor_or_delay]=child;
  work->repeat_delay=40;
  ++work->cursor_or_delay;
  if(work->cursor_or_delay==work->count) ++event->phase;
  break;
 }
 case 259: {
  u32 mask,control;
  AdvanceRamp(&work->ramp);
  UpdateCoordinateResource(gCoordinateResource,3,(s16)(0-work->ramp.value),32);
  work->auxiliary=PollAuxiliary(work->auxiliary);if(work->auxiliary!=0) break;
  work->resource=PollResource(work->resource,0);if(work->resource!=0) break;
  if((u8)PollPaletteArray(work->palettes,2)==0) break;
  mask=ReadDisplayMask(2);control=gDisplayShadow.control;control&=~mask;gDisplayShadow.control=control;
  mask=ReadDisplayMask(3);control=gDisplayShadow.control;control&=~mask;control&=0x9fff;gDisplayShadow.control=control;
  work->objects[0]=PollDefinitionObject(work->objects[0]);if(work->objects[0]!=0) break;
  work->objects[1]=PollDefinitionObject(work->objects[1]);if(work->objects[1]!=0) break;
  if((u8)PollDefinitionTaskArray(work->children,5)==0) break;
  event->phase=2;break;
 }
 }
 return 0;
}
