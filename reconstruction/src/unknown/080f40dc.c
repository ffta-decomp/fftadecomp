#define ADDRESS_0839AFC0 0x0839AFC0
#define ADDRESS_0839B008 0x0839B008
#define ADDRESS_0839B02C 0x0839B02C

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;void *record;u8 reserved[12];u16 mode;} Event;
typedef struct {u8 mode,pad;s16 x,y;u16 pad6;void *coordinates,*record;u32 output[3];void *first,*second,*third;} Work;
extern void *Coordinates(void*,s16*,s16*,int) __asm__("Coordinates");
extern void *CreateChild(int,int,int,int,int,void*,const void*,void*) __asm__("CreateChild");
extern void *CreateOther(void*,const void*,int,int,int,void*,int) __asm__("CreateOther");
extern void *Aux(const void*,int,int,int,void*) __asm__("Aux");
extern void *PollChild(void*) __asm__("PollChild");
extern void *PollOther(void*) __asm__("PollOther");
u32 RemainingBand43_000F40DC(void *parent,Event *event,Work *work)
{
 switch(event->phase){
 case 0:work->mode=event->mode;work->record=event->record;work->coordinates=Coordinates(work->record,&work->x,&work->y,0);break;
 case 256:{int flags,channel;
 work->first=CreateChild(work->x,work->y,0,1,3,work->output,(void*)ADDRESS_0839AFC0,parent);
 if(work->mode&1)flags=4;else flags=2;
 work->second=CreateOther(work->record,(void*)ADDRESS_0839B008,12,42,flags,parent,42);
 if(work->mode&1)channel=16;else channel=8;
 work->third=Aux((void*)ADDRESS_0839B02C,1,channel|4,0,parent);++event->phase;break;}
 case 257:work->first=PollChild(work->first);if(!work->first)++event->phase;break;
 case 258:work->second=PollOther(work->second);if(!work->second)event->phase=2;break;
 }return 0;
}
