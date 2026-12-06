#define ADDRESS_0810D34D 0x0810d34d
#define ADDRESS_083A2700 0x083a2700

#include "ffta/unsigned_types.h"
typedef signed int s32;
typedef struct { u16 phase,pad; void *actor;u32 unknown8,flags,unknown16;u16 definition,variant;u32 unknown24;} Event;
typedef struct {u8 count,ordinal,delay,flag,variant,unknown5[3];void *actor,*children[2],*opening;} Work;
extern void *OpenSequence(void*,const void*,u32,u32,const void*,void*) asm("OpenSequence");
extern void Cleanup(void) asm("Cleanup");
extern void *Poll(void*) asm("Poll");
extern u32 CountTargets(void*,u32) asm("CountTargets");
extern u32 PollChildren(void**,u32) asm("PollChildren");
extern void *GetTarget(void*,u32) asm("GetTarget");
extern void *CreateCallback(void*,u32,const void*,void*) asm("CreateCallback");
#define ADVANCE() do {register s32 advanced_phase asm("r0")=event->phase+1;asm volatile("" : "+r"(advanced_phase));next_phase=advanced_phase;goto store_phase;}while(0)
s32 OriginalAuthoredAction_0010D470(void *parent,Event *event,Work *work)
{
 Event child_event;
 s32 phase=event->phase,next_phase;
 switch(phase){
 case 0:{
  u32 count;
  work->variant=event->variant;
  work->actor=event->actor;
  if(event->flags&2)work->flag=1;
  count=2;
  if(work->variant!=0)count=0;
  work->opening=OpenSequence(work->actor,(void*)ADDRESS_083A2700,count,1,(void*)phase,parent);
  break;
 }
 case 1:Cleanup();break;
 case 256:{
  void *opening=Poll(work->opening);
  u32 count;
  work->opening=opening;
  if(opening!=0)break;
  count=CountTargets(work->actor,0);
  work->count=count;
  if((u8)count==0){next_phase=2;goto store_phase;}
  work->delay=1;
  ADVANCE();
 }
 case 257:{
  void **children=work->children;
  u32 delay,bits,slot,advanced;
  void *created;
  PollChildren(children,2);
  delay=work->delay-1;
  work->delay=delay;
  if((u8)delay!=0)break;
  bits=(u32)work->children[0];
  slot=((0U-bits)|bits)>>31;
  {
   Event *child_event_out=&child_event;
   child_event_out->definition=work->ordinal;
   child_event_out->actor=GetTarget(work->actor,work->ordinal);
   created=CreateCallback((void*)ADDRESS_0810D34D,32,child_event_out,parent);
  }
  {
   void **destination=children+slot;
   *destination=created;
  }
  work->delay=74;
  advanced=work->ordinal+1;
  work->ordinal=advanced;
  if((u8)advanced==work->count)ADVANCE();
  break;
 }
 case 258:
  if((u8)PollChildren(work->children,2)){
   next_phase=2;
store_phase:
   event->phase=next_phase;
  }
  break;
 }
 return 0;
}
