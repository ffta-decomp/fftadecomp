#define ADDRESS_083A2650 0x083A2650
#define ADDRESS_083A2668 0x083A2668
#define ADDRESS_083A267C 0x083A267C

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;void *record;u8 reserved[12];u16 mode;} Event;
typedef struct {u16 untouched;u8 mode,pad;s16 x,y;void *record,*coordinates;u32 output;void *first,*second,*aux;} Work;
extern void *Coordinates(void*,s16*,s16*,int) __asm__("Coordinates");
extern u32 Predicate(void*) __asm__("Predicate");
extern void *CreateChild(int,int,int,int,int,void*,const void*,void*) __asm__("CreateChild");
extern void *CreateOther(void*,const void*,int,int,int,void*,int) __asm__("CreateOther");
extern void *Aux(const void*,int,int,int,void*) __asm__("Aux");
extern void *PollChild(void*) __asm__("PollChild");
extern void *PollOther(void*) __asm__("PollOther");
u32 RemainingBand43_0010CB68(void *parent,Event *event,Work *work)
{
 switch(event->phase){
 case 0:work->mode=event->mode;work->record=event->record;work->coordinates=Coordinates(work->record,&work->x,&work->y,0);break;
 case 256:
 if((u8)Predicate(work->record)){
 work->first=CreateChild(work->x,work->y,0,1,1,&work->output,(void*)ADDRESS_083A2650,parent);
 work->aux=Aux((void*)ADDRESS_083A267C,1,20,20,parent);}
 work->second=CreateOther(work->record,(void*)ADDRESS_083A2668,12,0,34,parent,10);++event->phase;break;
 case 257:work->first=PollChild(work->first);if(work->first)break;++event->phase;break;
 case 258:work->second=PollOther(work->second);if(work->second)break;event->phase=2;break;
 }return 0;
}
