#define ADDRESS_083A1C78 0x083A1C78
#define ADDRESS_083A1CAC 0x083A1CAC
#define ADDRESS_088F1870 0x088F1870
#define ADDRESS_0894CB4C 0x0894CB4C
#define ADDRESS_0894D690 0x0894D690

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;void *record;u8 reserved[12];u16 mode,ordinal;} Event;
typedef struct {u8 mode,ordinal;s16 x,y;u16 untouched;void *record,*coordinates,*layer,*script,*child,*always,*aux;} Work;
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
extern void *CreateFirst(const void *,void *) __asm__("CreateFirst");
extern void *PollFirst(void *) __asm__("PollFirst");
extern void ResetLayer(void) __asm__("ResetLayer");
u32 RemainingBand43_0010A6E8(void *parent,Event *event,Work *work)
{
 switch(event->phase){
 case 0:work->mode=event->mode;work->ordinal=event->ordinal;work->record=event->record;work->coordinates=Coordinates(work->record,&work->x,&work->y,0);break;
 case 256:{int flags;
 if((u8)Predicate(work->record)){int channel;
 Setup(0,2,0,work->x,(s16)(work->y-12));
 work->layer=CreateLayer(0,(void*)ADDRESS_088F1870,975,6);
 {u32 mask=LayerMask(2);u16 *control=&DisplayControl;register u32 combined __asm__("r1")=*control|mask;__asm__("" : "+r"(combined));*control=combined;}
 work->script=CreateScript((void*)ADDRESS_0894D690,parent);
 work->child=CreateFirst((void*)ADDRESS_0894CB4C,parent);
 if(work->mode&1)channel=16;else channel=8;
 work->aux=Aux((void*)ADDRESS_083A1CAC,1,channel|4,0,parent);}
 if(work->mode&1)flags=4;else flags=2;
 work->always=CreateChild(work->record,(void*)ADDRESS_083A1C78,12,58,flags,parent,10);++event->phase;break;}
 case 257:
 work->script=PollScript(work->script);if(work->script)break;
 work->layer=PollLayer(work->layer,0);if(work->layer)break;
 work->child=PollFirst(work->child);if(work->child)break;
 {u32 mask=LayerMask(2);u16 *control=&DisplayControl;*control&=~mask;}
 ResetLayer();++event->phase;break;
 case 258:work->always=PollChild(work->always);if(work->always)break;event->phase=2;break;
 }return 0;
}
