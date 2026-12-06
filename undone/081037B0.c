typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct Task; struct Actor; struct Resource;
struct Event {u16 state;u8 pad2[2];void *a,*b,*c,*d;u16 index,variant,duration,pad26;};
struct Payload {
 u8 variant,pad1;u16 delay;s16 out_x,out_y;u8 cursor,child_status[3],leg_status[4],effect_complete,pad17[3];
 u16 points[4][2],base_x,base_y;struct Task *children[3],*legs[4];struct Resource *resources[2];void *unknown76;
 struct Task *positioned,*motion;struct Actor *owner,*actor;void *context,*handle;
 struct Task *setup,*actor_motion,*actor_effect,*effect;
};
struct PackedPoint {unsigned x:16;unsigned y:16;};
extern void Copy(void *,const void *,u32);
extern struct Task *StartSetup(struct Actor *,const void *,u32,u32,u32,struct Task *);
extern void ResetSetup(void);
extern struct Task *PollSetup(struct Task *);
extern u32 IsUnavailable(struct Actor *);
extern struct Task *ResolveEffectActor(struct Actor *,struct Actor **,u32,u32,u8 *,const void *,u32,u32,struct Task *);
extern void *GetHandle(struct Actor *,u32);
extern void *GetContext(void *);
extern void GetCoordinates(void *,u16 *,u16 *,u16 *);
extern u32 GetOrientation(struct Actor *);
extern u32 ArcTan2(s16,s16);
extern int Divide(int,int);
extern u32 Sin(u32);
extern u32 Cos(u32);
extern u32 Child(struct Task *,struct Event *,void *);
extern u32 Leg(struct Task *,struct Event *,void *);
extern struct Task *CreateTask(u32 (*)(struct Task *,struct Event *,void *),u16,struct Event *,struct Task *);
extern void SetActorFlag(struct Actor *,u32);
extern struct Resource *CreateResource(const void *,u16,s16,s16,s16,u8,u8);
extern struct Task *StartEffect(const void *,u32,u32,u32,struct Task *);
extern void StartCoordinateEffect(s16,s16,u32);
extern struct Resource *PollResource(struct Resource *);
extern void SetOption(struct Resource *,u8);
extern void ClearResourceFlag(struct Resource *);
extern u32 PollChildren(struct Task **,u16);
extern u32 PollResources(struct Resource **,u16);
extern u32 NeedsFinalEffect(struct Actor *,u32);
extern void *ProjectActor(void *,s16 *,s16 *,u32);
extern struct Task *StartPositioned(s16,s16,u32,u32,u32,struct Resource **,const void *,struct Task *);
extern struct Task *StartMotion(const void *,struct Task *);
extern struct Task *StartActorMotion(void *,const void *,u16,u16,u16,struct Task *,u16);
extern struct Task *PollMotion(struct Task *);
extern struct Task *PollPositioned(struct Task *);
extern u32 ActorFinished(struct Actor *);
extern struct Task *PollActorMotion(struct Task *);
extern const u16 OffsetsA[4],OffsetsB[4],OffsetsC[4],OffsetsD[4],OffsetsE[4],OffsetsF[4];
extern const u8 ChildVariants[3];
__asm__(".global Copy\n.thumb_set Copy,0x081443fd\n.global StartSetup\n.thumb_set StartSetup,0x080e03f9\n.global ResetSetup\n.thumb_set ResetSetup,0x080d38b5\n.global PollSetup\n.thumb_set PollSetup,0x080e05dd\n.global IsUnavailable\n.thumb_set IsUnavailable,0x080d3b55\n.global ResolveEffectActor\n.thumb_set ResolveEffectActor,0x080ddf69\n.global GetHandle\n.thumb_set GetHandle,0x080dd4a5\n.global GetContext\n.thumb_set GetContext,0x080dd4c5\n.global GetCoordinates\n.thumb_set GetCoordinates,0x080dbda1\n.global GetOrientation\n.thumb_set GetOrientation,0x080dbc89\n.global ArcTan2\n.thumb_set ArcTan2,0x08141861\n.global Divide\n.thumb_set Divide,0x08141871\n.global Sin\n.thumb_set Sin,0x08007a4d\n.global Cos\n.thumb_set Cos,0x08007a61\n.global Child\n.thumb_set Child,0x081031ad\n.global Leg\n.thumb_set Leg,0x08103511\n.global CreateTask\n.thumb_set CreateTask,0x08005b6d\n.global SetActorFlag\n.thumb_set SetActorFlag,0x080de3bd\n.global CreateResource\n.thumb_set CreateResource,0x080d5dd5\n.global StartEffect\n.thumb_set StartEffect,0x080dfd8d\n.global StartCoordinateEffect\n.thumb_set StartCoordinateEffect,0x0801bb0d\n.global PollResource\n.thumb_set PollResource,0x08011485\n.global SetOption\n.thumb_set SetOption,0x08011139\n.global ClearResourceFlag\n.thumb_set ClearResourceFlag,0x08011199\n.global PollChildren\n.thumb_set PollChildren,0x080e0571\n.global PollResources\n.thumb_set PollResources,0x080d5f25\n.global NeedsFinalEffect\n.thumb_set NeedsFinalEffect,0x080d8859\n.global ProjectActor\n.thumb_set ProjectActor,0x080dd749\n.global StartPositioned\n.thumb_set StartPositioned,0x080d6099\n.global StartMotion\n.thumb_set StartMotion,0x080d4705\n.global StartActorMotion\n.thumb_set StartActorMotion,0x080dcfe5\n.global PollMotion\n.thumb_set PollMotion,0x080d4775\n.global PollPositioned\n.thumb_set PollPositioned,0x080d6135\n.global ActorFinished\n.thumb_set ActorFinished,0x080de245\n.global PollActorMotion\n.thumb_set PollActorMotion,0x080dba5d\n.global OffsetsA\n.set OffsetsA,0x08149dfc\n.global OffsetsB\n.set OffsetsB,0x08149e04\n.global ChildVariants\n.set ChildVariants,0x08149e0c\n.global OffsetsC\n.set OffsetsC,0x08149e10\n.global OffsetsD\n.set OffsetsD,0x08149e18\n.global OffsetsE\n.set OffsetsE,0x08149e20\n.global OffsetsF\n.set OffsetsF,0x08149e28");

u32 RemainingBand43_001037B0(struct Task *task,struct Event *event,struct Payload *state)
{
 u16 table_a[4],table_b[4],out_a_x,out_a_y,out_a_z;
 struct Event child_event;
 u16 out_b_x,out_b_y,out_b_z,table_c[4],table_d[4],out_c_x,out_c_y,out_c_z;
 struct Event leg_event;
 struct PackedPoint point;
 switch(event->state) {
 case 257: {
  u32 orientation;int dx,dy;u8 i;
  Copy(table_a,OffsetsA,8);Copy(table_b,OffsetsB,8);
  if(!state->effect_complete)break;
  state->handle=GetHandle(state->owner,0);
  state->context=GetContext(state->handle);
  GetCoordinates(state->context,&out_a_x,&out_a_y,&out_a_z);
  state->base_x=out_a_x;state->base_y=out_a_y-16;
  orientation=(u8)GetOrientation(state->actor);
  state->points[0][0]=table_a[orientation]+state->base_x;
  state->points[0][1]=table_b[orientation]+state->base_y;
  dx=(s16)state->base_x-(s16)state->points[0][0];
  dy=(s16)state->base_y-(s16)state->points[0][1];
  orientation=(u16)ArcTan2((s16)dx,(s16)dy)>>8;
  dx=Divide(dx,4);dy=Divide(dy,4);
  for(i=1;i<=3;i++) {state->points[i][0]=state->points[i-1][0]+dx;state->points[i][1]=state->points[i-1][1]+dy;}
  dx=((s16)Sin(orientation)*40)>>8;dy=((s16)Cos(orientation)*40)>>8;
  for(i=1;i<=3;i++) {if(i&1) {state->points[i][0]-=dx;state->points[i][1]+=dy;}else {state->points[i][0]+=dx;state->points[i][1]-=dy;}}
  event->state++;break;
 }
 case 0:
  state->variant=event->variant;
  state->owner=event->a;
  state->setup=StartSetup(state->owner,(void *)0x0839f1e8,state->variant?0:5,0,0,task);
  break;
 case 1: ResetSetup();break;
 case 256:
  state->setup=PollSetup(state->setup);
  if(state->setup)break;
  if((u8)IsUnavailable(state->owner)) {event->state=2;break;}
  state->actor_effect=ResolveEffectActor(state->owner,&state->actor,0x8007,1,&state->effect_complete,(void *)0x0839f268,5,0,task);
  event->state++;break;
 case 258: {
  u8 *variants=(u8 *)table_a,i;
  Copy(table_a,ChildVariants,3);
  GetCoordinates(state->actor,&out_b_x,&out_b_y,&out_b_z);
  point.x=out_b_x;point.y=out_b_y-12;
  child_event.a=&point;child_event.b=state->points;
  for(i=0;i<=2;i++) {child_event.c=&state->child_status[i];child_event.index=i;child_event.variant=variants[i];state->children[i]=CreateTask(Child,288,&child_event,task);}
  event->state++;break;
 }
 case 259: {
  u32 orientation;u8 i;
  Copy(table_a,OffsetsC,8);Copy(table_b,OffsetsD,8);Copy(table_c,OffsetsE,8);Copy(table_d,OffsetsF,8);
  if(!state->child_status[0] || !state->child_status[1] || !state->child_status[2])break;
  SetActorFlag(state->actor,0);
  GetCoordinates(state->actor,&out_c_x,&out_c_y,&out_c_z);
  orientation=(u8)GetOrientation(state->actor);
  state->resources[0]=CreateResource((void *)0x08502a10,11,(s16)(table_c[orientation]+out_c_x),(s16)(table_d[orientation]+out_c_y),0x393,6,0);
  state->effect=StartEffect((void *)0x0839f27c,2,4,0,task);
  for(i=0;i<=2;i++)state->child_status[i]=2;
  StartCoordinateEffect((s16)(table_a[orientation]+state->base_x),(s16)(table_b[orientation]+state->base_y),60);
  event->state++;break;
 }
 case 260:
  state->resources[0]=PollResource(state->resources[0]);
  if(state->resources[0] || state->child_status[0]!=3)break;
  state->resources[0]=CreateResource((void *)0x08502a10,11,(s16)state->points[0][0],(s16)state->points[0][1],0x393,6,0);
  SetOption(state->resources[0],255);ClearResourceFlag(state->resources[0]);state->delay=20;event->state++;break;
 case 261:
  state->delay--;
  if(state->delay)break;
  state->resources[1]=CreateResource((void *)0x08502a10,12,(s16)state->points[0][0],(s16)state->points[0][1],0x393,6,0);
  SetOption(state->resources[1],255);ClearResourceFlag(state->resources[1]);event->state++;break;
 case 262:
  state->cursor=0;
  do {leg_event.index=state->cursor;leg_event.a=&state->points[state->cursor];leg_event.b=(u8 *)state+24+4*state->cursor;leg_event.c=&state->leg_status[state->cursor];state->legs[state->cursor]=CreateTask(Leg,72,&leg_event,task);state->cursor++;}while(state->cursor<=3);
  state->cursor=0;state->delay=24;event->state++;break;
 case 263:
  if(state->delay) {state->delay--;if(state->delay)break;}
  if(!state->leg_status[0])break;
  state->leg_status[0]=2;state->cursor++;event->state++;break;
 case 264: {
  u8 *status=&state->leg_status[state->cursor];
  if(*status<=1 && state->leg_status[state->cursor-1]==3) {*status=2;state->cursor++;}
  PollChildren(state->legs,4);
  if(state->cursor>3 && (u8)PollResources(state->resources,2))event->state++;
  break;
 }
 case 265:
  if(!(u8)PollChildren(state->children,3) || state->leg_status[3]<=2)break;
  if(!(u8)NeedsFinalEffect(state->owner,0)) {event->state=266;break;}
  state->context=ProjectActor(state->handle,&state->out_x,&state->out_y,0);
  state->positioned=StartPositioned(state->out_x,state->out_y,0,1,2,&state->resources[0],(void *)0x0839f224,task);
  state->motion=StartMotion((void *)0x089492dc,task);
  state->actor_motion=StartActorMotion(state->handle,(void *)0x0839f254,12,20,4,task,20);
  state->effect=StartEffect((void *)0x0839f274,1,20,0,task);event->state++;break;
 case 266:
  if(!(u8)PollChildren(state->legs,4))break;
  state->motion=PollMotion(state->motion);if(state->motion)break;
  state->positioned=PollPositioned(state->positioned);if(state->positioned)break;
  if(!(u8)ActorFinished(state->actor))break;
  state->actor_motion=PollActorMotion(state->actor_motion);if(state->actor_motion)break;
  event->state=2;break;
 }
 return 0;
}
