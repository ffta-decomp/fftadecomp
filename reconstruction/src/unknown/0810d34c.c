#define ADDRESS_083A2718 0x083A2718
#define ADDRESS_083A272C 0x083A272C
#define ADDRESS_088F2D60 0x088F2D60
#define ADDRESS_0894DE24 0x0894DE24

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;void *record;u8 reserved[12];u16 mode;} Event;
typedef struct {u16 untouched;u8 mode,pad;s16 x,y;void *record,*coordinates,*layer,*script,*child,*aux;} Work;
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
u32 RemainingBand43_0010D34C(void *parent,Event *event,Work *work)
{
 switch(event->phase){
 case 0:work->mode=event->mode;work->record=event->record;work->coordinates=Coordinates(work->record,&work->x,&work->y,0);break;
 case 256:
 Setup(0,2,0,work->x,(s16)(work->y-32));
 work->layer=CreateLayer(0,(void*)ADDRESS_088F2D60,965,6);
 {u32 mask=LayerMask(2);u16 *control=&DisplayControl;u32 current=*control;current|=mask;*control=current;}
 work->script=CreateScript((void*)ADDRESS_0894DE24,parent);
 work->child=CreateChild(work->record,(void*)ADDRESS_083A2718,12,55,10,parent,55);
 work->aux=Aux((void*)ADDRESS_083A272C,1,20,0,parent);
 ++event->phase;break;
 case 257:{u32 was;
 work->layer=PollLayer(work->layer,0);if(work->layer)break;
 {u32 script_bits=(u32)work->script;was=(script_bits | (0u-script_bits)) >> 31;}
 work->script=PollScript(work->script);if(work->script)break;
 if(was){u32 mask=LayerMask(2);u16 *control=&DisplayControl;*control&=~mask;}
 ++event->phase;break;}
 case 258:work->child=PollChild(work->child);if(work->child)break;event->phase=2;break;
 }return 0;
}
