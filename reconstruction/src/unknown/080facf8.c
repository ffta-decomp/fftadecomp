#define ADDRESS_0839CB44 0x0839CB44
#define ADDRESS_0839CB94 0x0839CB94

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;void *record;u8 reserved[12];u16 mode,hold;} Event;
typedef struct {u8 mode,pad;u16 timer;s16 x,y;void *coordinates,*record;u32 output[2];void *child,*aux;} Work;
extern void *Coordinates(void*,s16*,s16*,int) __asm__("Coordinates");
extern void *CreateChild(int,int,int,int,int,void*,const void*,void*) __asm__("CreateChild");
extern void *Aux(const void*,int,int,int,void*) __asm__("Aux");
extern void *PollChild(void*) __asm__("PollChild");
u32 RemainingBand43_000FACF8(void *parent,Event *event,Work *work)
{
 switch(event->phase){
 case 0:work->mode=event->mode;work->timer=event->hold+1;work->record=event->record;work->coordinates=Coordinates(work->record,&work->x,&work->y,0);break;
 case 1:break;
 case 256:if(--work->timer)break;
 work->child=CreateChild(work->x,work->y,0,1,2,work->output,(void*)ADDRESS_0839CB44,parent);
 work->aux=Aux((void*)ADDRESS_0839CB94,1,4,0,parent);++event->phase;break;
 case 257:work->child=PollChild(work->child);if(!work->child)event->phase=2;break;
 }return 0;
}
