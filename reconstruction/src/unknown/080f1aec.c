#define ADDRESS_03000940 0x03000940
#define ADDRESS_0839A58C 0x0839a58c
#define ADDRESS_088F5B78 0x088f5b78
#define ADDRESS_0894848C 0x0894848c
#define ADDRESS_0894B268 0x0894b268
#define ADDRESS_0894B554 0x0894b554
#define ADDRESS_0894D69C 0x0894d69c

#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef struct {u16 phase,unused2;void *record;} SceneEvent;
typedef struct {s16 x,y;u32 unused4;void *blend;void *scripts[3];void *record;void *auxiliary;} SceneWork;
extern void CreateModel(const void *,u32,u32,int,int,u32) __asm__("CreateModel");
extern void *CreateBlend(const void *,void *) __asm__("CreateBlend");
extern void ConfigureBlend(void *,u32,u32) __asm__("ConfigureBlend");
extern void *CreateScript(const void *,void *) __asm__("CreateScript");
extern void *CreateAuxiliary(const void *,u32,u32,u32,void *) __asm__("CreateAuxiliary");
extern u32 PollScripts(void **,u32) __asm__("PollScripts");
extern void *PollBlend(void *) __asm__("PollBlend");
extern u32 LayerControlMask(u32) __asm__("LayerControlMask");
u32 RemainingBand43_000F1AEC(void *parent,SceneEvent *event,SceneWork *work)
{
 switch(event->phase) {
 case 0:
  work->record=event->record;
  work->x=120;
  work->y=56;
  break;
 case 256: {
  void *created;
  CreateModel((const void *)ADDRESS_088F5B78,1,3,work->x,(s16)((u16)work->y-2),0);
  created=CreateBlend((const void *)ADDRESS_0894D69C,parent);
  work->blend=created;
  ConfigureBlend(created,8,255);
  work->scripts[0]=CreateScript((const void *)ADDRESS_0894B554,parent);
  work->scripts[1]=CreateScript((const void *)ADDRESS_0894848C,parent);
  work->scripts[2]=CreateScript((const void *)ADDRESS_0894B268,parent);
  work->auxiliary=CreateAuxiliary((const void *)ADDRESS_0839A58C,1,4,0,parent);
  ++event->phase;
  break;
 }
 case 257:
  if((u8)PollScripts(work->scripts,3)!=0) {
   work->blend=PollBlend(work->blend);
   if(work->blend==0) {
    *(u16 *)ADDRESS_03000940&=~LayerControlMask(3);
    ++event->phase;
   }
  }
  break;
 case 258:
  event->phase=2;
  break;
 }
 return 0;
}
