#define ADDRESS_03000940 0x03000940
#define ADDRESS_08399D7C 0x08399d7c
#define ADDRESS_08399D94 0x08399d94
#define ADDRESS_08399DA8 0x08399da8
#define ADDRESS_088EA4E0 0x088ea4e0
#define ADDRESS_088EDF1C 0x088edf1c
#define ADDRESS_08949750 0x08949750
#define ADDRESS_0894D6A8 0x0894d6a8

typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct{u16 state,pad;void *record;u8 unused[12];u16 flags;}Event;
typedef struct{u8 flags,pad;u16 timer,x,y;void *record,*actor,*node,*coord,*raster,*sequence,*background,*request,*extra;}Work;
extern void *ActorPosition(void*,u16*,u16*,u16*);extern u32 ActorFlag(void*);extern void *Coordinates(int,int,u32,u32,u32,void*,const void*,void*);extern void *Request(void*,const void*,u32,u32,u32,void*,u32);extern void *Extra(const void*,u32,u32,u32,void*);extern void LoadBackground(const void*,u32,u32,u32,u32);extern void PlaceBackground(u32,u32,u32,int,int);extern void *CreateRaster(u32,const void*,u32,u32);extern u32 LayerMask(u32);extern void *Sequence(const void*,void*);extern void *Background(const void*,void*);extern void *PollRaster(void*,u32);extern void StopSequence(void*);extern void *PollCoord(void*);extern void *PollBackground(void*);extern void *Poll(void*);
u32 RemainingBand43_000F03D0(void *task,Event *event,Work *work){u32 flags;
switch(event->state){
case 0:
 work->flags=event->flags;work->record=event->record;work->actor=ActorPosition(work->record,&work->x,&work->y,0);
 if((u8)ActorFlag(work->actor))work->y-=8;break;
case 1:break;
case 256:
 work->coord=Coordinates((s16)work->x,(s16)work->y,0,1,1,&work->node,(const void*)ADDRESS_08399D7C,task);
 if(work->flags&1)flags=4;else flags=2;
 work->request=Request(work->record,(const void*)ADDRESS_08399D94,12,60,flags,task,60);
 if(work->flags&1)flags=16;else flags=8;
 work->extra=Extra((const void*)ADDRESS_08399DA8,1,flags|4,0,task);work->timer=30;event->state++;break;
case 257:
 if(--work->timer)break;
 LoadBackground((const void*)ADDRESS_088EA4E0,6,0,0,1);
 PlaceBackground(0,2,0,(s16)work->x,(s16)work->y);
 work->raster=CreateRaster(0,(const void*)ADDRESS_088EDF1C,977,6);
 {u32 mask=LayerMask(2);register u32 display asm("r1")=*(u16*)ADDRESS_03000940;asm("" : "+r"(display));display|=mask;*(u16*)ADDRESS_03000940=display;}
 work->sequence=Sequence((const void*)ADDRESS_08949750,task);
 work->background=Background((const void*)ADDRESS_0894D6A8,task);event->state++;break;
case 258:
 {u32 old_nonzero=((0u-(u32)work->raster)|(u32)work->raster)>>31;void *value=PollRaster(work->raster,0);work->raster=value;
 if(old_nonzero){if(value)break;{u32 mask=LayerMask(2);*(u16*)ADDRESS_03000940&=~mask;}StopSequence(work->sequence);work->sequence=value;}}
 if(work->raster)break;
 work->coord=PollCoord(work->coord);if(work->coord)break;
 work->background=PollBackground(work->background);if(work->background)break;
 work->request=Poll(work->request);if(work->request)break;
 event->state=2;break;
}return 0;
}
