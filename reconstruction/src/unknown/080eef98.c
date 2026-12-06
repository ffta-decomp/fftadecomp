#define ADDRESS_08399A04 0x08399A04
#define ADDRESS_08399A1C 0x08399A1C
#define ADDRESS_088ED7EC 0x088ED7EC
#define ADDRESS_08949474 0x08949474
#define ADDRESS_0894D690 0x0894D690

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;void *record;u8 reserved[12];u16 mode,ordinal;} Event;
typedef struct {u8 mode,ordinal;s16 x,y;u16 untouched;void *record,*coordinates,*layer;u32 output;void *first,*script,*second,*always,*aux;} Work;
extern u16 DisplayControl __asm__("DisplayControl");
extern void *Coordinates(void *,s16 *,s16 *,int) __asm__("Coordinates");
extern void Setup(int,int,int,int,int) __asm__("Setup");
extern void *CreateLayer(int,const void *,int,int) __asm__("CreateLayer");
extern u32 LayerMask(u32) __asm__("LayerMask");
extern void *CreateScript(const void *,void *) __asm__("CreateScript");
extern void *CreateChild(void *,const void *,int,int,int,void *,int) __asm__("CreateChild");
extern void *Aux(const void *,int,int,int,void *) __asm__("Aux");
extern void *PollLayer(void *,int) __asm__("PollLayer");
extern void *PollScript(void *) __asm__("PollScript");
extern void *PollChild(void *) __asm__("PollChild");
extern u32 Predicate(void *) __asm__("Predicate");
extern void *CreateFirst_unused(const void *,void *) __asm__("CreateFirst_unused");
extern void *PollFirst(void *) __asm__("PollFirst");
extern void ResetLayer(void) __asm__("ResetLayer");
extern void *CreateFirst(int,int,int,int,int,void*,const void*,void*) __asm__("CreateFirst");
extern void *PollAnimation(void*) __asm__("PollAnimation");
u32 RemainingBand43_000EEF98(void *parent,Event *event,Work *work)
{
 switch(event->phase){
 case 0:work->mode=event->mode;work->record=event->record;work->coordinates=Coordinates(work->record,&work->x,&work->y,0);break;
 case 256:{int flags,channel;
 Setup(0,2,0,work->x,work->y);
 work->layer=CreateLayer(0,(void*)ADDRESS_088ED7EC,957,6);
 {u32 mask=LayerMask(2);u16 *control=&DisplayControl;register u32 combined __asm__("r1")=*control|mask;__asm__("" : "+r"(combined));*control=combined;}
 work->first=CreateFirst(work->x,work->y,0,1,1,&work->output,(void*)ADDRESS_08399A04,parent);
 work->script=CreateScript((void*)ADDRESS_0894D690,parent);
 work->second=CreateFirst_unused((void*)ADDRESS_08949474,parent);
 if(work->mode&1)flags=4;else flags=2;
 work->always=CreateChild(work->record,0,12,0,flags,parent,55);
 if(work->mode&1)channel=16;else channel=8;
 work->aux=Aux((void*)ADDRESS_08399A1C,1,channel|4,0,parent);++event->phase;break;}
 case 257:{u32 bits,was;void *old;
 work->layer=PollLayer(work->layer,0);if(work->layer)break;
 work->script=PollScript(work->script);if(work->script)break;
 old=work->second;bits=(u32)old;was=((0U-bits)|bits)>>31;
 work->second=PollFirst(old);if(work->second)break;
 if(was){u32 mask=LayerMask(2);u16 *control=&DisplayControl;*control&=~mask;}
 work->first=PollAnimation(work->first);if(work->first)break;
 ++event->phase;break;}
 case 258:work->always=PollChild(work->always);if(work->always)break;event->phase=2;break;
 }return 0;
}
