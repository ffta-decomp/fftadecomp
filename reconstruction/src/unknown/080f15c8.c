#define ADDRESS_0839A56C 0x0839A56C
#define ADDRESS_0894B268 0x0894B268
#define ADDRESS_0894B504 0x0894B504
#define ADDRESS_0894D97C 0x0894D97C

#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef struct {u16 phase,pad; void *record;} Event;
typedef struct {s16 x,y;u8 timer,pad[3];void *blend,*scriptA,*scriptB,*window,*record,*aux;} Work;
typedef struct {u16 control;u8 pad[56];volatile u8 b58,b59,b60,b61;u8 b62;volatile u8 b63,b64,b65,b66,b67,b68;u8 pad69[5];volatile u8 b74;} Shadow;
extern void *CreateBlend(const void *,void *) __asm__("CreateBlend");
extern void *CreateWindow(int,int,int,void *) __asm__("CreateWindow");
extern void *CreateScript(const void *,void *) __asm__("CreateScript");
extern void *CreateAux(const void *,int,int,int,void *) __asm__("CreateAux");
extern void *PollBlend(void *) __asm__("PollBlend");
extern void *PollScript(void *) __asm__("PollScript");
extern void *PollWindow(void *) __asm__("PollWindow");
extern Shadow DisplayShadow __asm__("DisplayShadow");
u32 RemainingBand43_000F15C8(void *parent,Event *event,Work *work)
{
 switch(event->phase) {
 case 0: work->record=event->record; work->x=104;work->y=40;break;
 case 256: {
 Shadow *shadow;
 work->blend=CreateBlend((void *)ADDRESS_0894D97C,parent);
 work->window=CreateWindow(work->x,work->y,1,parent);
 shadow=&DisplayShadow;
 shadow->b66=63;
 shadow->b67=63;
 shadow->b68=31;
 shadow->b59=0;
 shadow->b58=0;
 shadow->b63=0;
 shadow->b62=255;
 shadow->b61=0;
 shadow->b60=0;
 shadow->b65=0;
 shadow->b64=-1;
 shadow->control|=0x6000;
 work->scriptA=CreateScript((void *)ADDRESS_0894B504,parent);
 work->scriptB=CreateScript((void *)ADDRESS_0894B268,parent);
 work->aux=CreateAux((void *)ADDRESS_0839A56C,1,4,0,parent);
 work->timer=28;++event->phase;break;
 }
 case 257:
 if(work->timer) {
 Shadow *shadow;
 --work->timer;
 if(work->timer) break;
 shadow=&DisplayShadow;
 shadow->control&=0x9FFF;
 shadow->b74=0;
 }
 work->blend=PollBlend(work->blend);if(work->blend)break;
 work->scriptA=PollScript(work->scriptA);if(work->scriptA)break;
 work->scriptB=PollScript(work->scriptB);if(work->scriptB)break;
 work->window=PollWindow(work->window);if(work->window)break;
 ++event->phase;break;
 case 258:event->phase=2;break;
 }
 return 0;
}
