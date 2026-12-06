#define ADDRESS_083975CC 0x083975cc
#define ADDRESS_08397614 0x08397614

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;
typedef struct {u16 phase,pad;void *record;} Event;
typedef struct {u16 unknown0;s16 x,y;u16 unknown6;void *record,*object;u8 output[12];void *positioned,*sequence;} Work;
extern void *GetRecordObject(void*,s16*,s16*,s16*) __asm__("GetRecordObject");
extern u32 HasRecordCondition(void*) __asm__("HasRecordCondition");
extern void *CreatePositioned(s32,s32,s32,u32,u32,void*,const void*,void*) __asm__("CreatePositioned");
extern void *CreateRecordSequence(void*,const void*,u32,u32,u32,void*) __asm__("CreateRecordSequence");
extern void *PollPositioned(void*) __asm__("PollPositioned");
extern void *PollSequence(void*) __asm__("PollSequence");
s32 RemainingBand43_000E6D54(void *parent,Event *event,Work *work)
{
 s32 phase=event->phase;
 switch(phase){
 case 0:{
  u32 kind,delay;
  work->record=event->record;
  work->object=GetRecordObject(work->record,&work->x,&work->y,0);
  kind=1;delay=45;
  if((u8)HasRecordCondition(work->record)){kind=3;delay=0;}
  if(kind!=3)
   work->positioned=CreatePositioned(work->x,work->y,0,1,3,work->output,(void*)ADDRESS_083975CC,parent);
  work->sequence=CreateRecordSequence(work->record,(void*)(ADDRESS_08397614+20*kind),12,delay,12,parent);
  break;
 }
 case 1:break;
 case 256:{
  void *positioned=PollPositioned(work->positioned);
  work->positioned=positioned;
  if(positioned==0){
   void *sequence=PollSequence(work->sequence);
   work->sequence=sequence;
   if(sequence==0)event->phase=2;
  }
  break;
 }
 }
 return 0;
}
