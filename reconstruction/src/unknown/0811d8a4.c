#define ADDRESS_03000940 0x03000940
#define ADDRESS_083A6FD4 0x083a6fd4
#define ADDRESS_083A6FEC 0x083a6fec
#define ADDRESS_083A7004 0x083a7004
#define ADDRESS_083A70BC 0x083a70bc
#define ADDRESS_083A70C4 0x083a70c4
#define ADDRESS_088F53DC 0x088f53dc
#define ADDRESS_0894AC90 0x0894ac90
#define ADDRESS_0894DDBC 0x0894ddbc

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct{u16 state,pad;void *actor;void **reference;}Event;
typedef struct{u16 counter,x,y,pad;void *actor;void **reference;void *coord1,*node1,*coord2,*node2,*coord3,*nodes[7],*background,*sequence,*extra;}Work;
extern void Position(void*,u16*,u16*);extern void Background(const void*,u32,u32,int,int,u32);extern void *CreateBackground(const void*,void*);extern void *Coordinates(int,int,u32,u32,u32,void*,const void*,void*);extern void *Extra(const void*,u32,u32,u32,void*);extern u32 Signal(void*);extern void ClearSignal(void*);extern void *PollCoord(void*);extern void *Sequence(const void*,void*);extern void *PollBackground(void*);extern u32 LayerMask(u32);extern void ClearBackground(void);extern void *Poll(void*);extern void *PollSequence(void*);
u32 RemainingBand43_0011D8A4(void *task,Event *event,Work *work){
switch(event->state){
case 0:work->actor=event->actor;work->reference=event->reference;Position(work->actor,&work->x,&work->y);break;
case 1:break;
case 256:
 Background((const void*)ADDRESS_088F53DC,0,2,(s16)work->x,(s16)(work->y-24),0);
 work->background=CreateBackground((const void*)ADDRESS_0894DDBC,task);
 work->coord1=Coordinates((s16)work->x,(s16)(work->y-36),0,1,1,&work->node1,(const void*)ADDRESS_083A6FD4,task);
 work->extra=Extra((const void*)ADDRESS_083A70BC,1,4,0,task);event->state++;break;
case 257:
 if(!(u8)Signal(*work->reference))break;
 work->coord1=PollCoord(work->coord1);if(work->coord1)break;
 ClearSignal(*work->reference);
 work->coord2=Coordinates((s16)work->x,(s16)(work->y-24),0,1,1,&work->node2,(const void*)ADDRESS_083A6FEC,task);
 work->sequence=Sequence((const void*)ADDRESS_0894AC90,task);
 work->extra=Extra((const void*)ADDRESS_083A70C4,1,4,0,task);event->state++;break;
case 258:
 work->coord2=PollCoord(work->coord2);if(work->coord2)break;
 work->coord3=Coordinates((s16)work->x,(s16)(work->y-24),0,1,7,work->nodes,(const void*)ADDRESS_083A7004,task);event->state++;break;
case 259:
 work->background=PollBackground(work->background);if(work->background)break;
 work->coord3=PollCoord(work->coord3);if(work->coord3)break;
 {u32 mask=LayerMask(2);*(u16*)ADDRESS_03000940&=~mask;}
 ClearBackground();
 {void *value=Poll(*work->reference);*work->reference=value;if(value)break;}
 work->sequence=PollSequence(work->sequence);if(work->sequence)break;
 event->state=2;break;
}return 0;
}
