typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32; enum { DURATION_BIAS_SHIFTED = 0x0c000000u };
typedef struct {u16 x,y,z;} Point;
typedef struct {u16 x,y,z, preserved;} StackPoint;
typedef union {StackPoint point; struct {u32 xy, z_and_padding;} words;} FirstPoint;
typedef struct {u16 c[3];} IndexedPoint;
typedef union {u8 bytes[12];u16 value;} Tween;
typedef struct {u16 x,z;} Offset;
typedef struct {u32 words[3];} OffsetCopyPrefix;typedef union {Offset values[4];struct {OffsetCopyPrefix first;u32 tail;} copy;} OffsetTable;
typedef struct {u16 phase,pad;void *record;u8 *shared;u8 reserved[8];u16 mode;} Event;
typedef struct {u8 reserved0[4];u16 counter;u8 mode,signal;u8 *shared;s8 orientation;u8 timing,pad14[2];void *main,*children[4];u8 bufferA[120],bufferB[120],bufferC[120],bufferD[120];u8 flag,bindings[4],pad521[3];Point source,target;void *motionA,*motionB,*actor,*intro,*record,*signalTask,*effect;Tween a,b,c;} Work;
extern const OffsetTable Offsets;
extern u8 InitialBindings[];
extern u8 ReturnBindings[];
extern void *Intro(void*,const void*,int,int,int,void*);
extern void *PollIntro(void*);
extern void *Nested(void*);
extern void Source(void*,u16*,u16*,u16*);
extern void Destination(void*,u16*,u16*,u16*);
extern u32 Orientation(void*);
extern void *CreateModels(u32,const Point*,void**);
extern u32 Root(u32);
extern s32 Divide(s32,s32);
extern void *Motion(void**,const void*,const void*,int,int,void*,void*,void*,int,void*);
extern u32 Started(void*);
extern void Attach(void*,void**,int);
extern void ActorMode(void*,int);
extern void Stop(void*);
extern void Visible(void*,int);
extern void *Aux(const void*,int,int,int,void*);
extern void UpdateModels(Work*);
extern u32 Complete(void*);
extern void Flag(void*,int);
extern void *Tick(void*);
extern void *Begin(void*,void**,u32,int,u8*,const void*,int,u32,void*);
extern void InitTween(Tween*,int,int,int);
extern void Step(Tween*);
extern u32 Done(Tween*);
extern void ReadPosition(void*,s16*,s16*,s16*);
extern void Position(void*,int,int,int);
extern void Transform(void*,int,int,int);
extern void Active(void*,int);
extern void *RecordPart(void*,int);
extern void UpdateRecord(void*,int);
extern u32 RecordMode(void*,int);
extern void Destroy(void*);
extern void DestroyChildren(void**,int);
extern const u8 data_0839EF98[];
extern const u8 data_0839EFB4[];
extern const u8 data_0839EFB0[];
u32 RemainingBand43_001023E8(void *node,Event *event,Work *work)
{
 switch(event->phase){
 case 0:
 work->record=event->record;work->shared=event->shared;work->mode=event->mode;
 work->intro=Intro(work->record,data_0839EF98,2,7,0,node);work->actor=Nested(work->record);
 Source(work->actor,&work->source.x,&work->source.y,&work->source.z);work->orientation=Orientation(work->actor);
 Destination(work->record,&work->target.x,&work->target.y,&work->target.z);*work->shared=0;break;
 case 256:{void *intro=PollIntro(work->intro);work->intro=intro;
 if(!intro){FirstPoint first,last;StackPoint from;u32 xy_mask;void **main_slot;register StackPoint *firstPtr __asm__("r6");StackPoint *fromPtr,*lastPtr;register void *motion_buffer __asm__("r8");register const Point *source __asm__("r10");register const Point *target __asm__("r9");register u32 high_mask __asm__("r4");register u32 zero __asm__("r5");register u32 i __asm__("r2");u32 dx,dz,flat,duration;register u32 dy __asm__("r4");register int timing __asm__("ip");int orientation;void *buffer_b,*buffer_c;
 work->main=CreateModels(work->mode,&work->source,work->children);work->flag=(u32)intro;
 i=0;__asm__("" : : "r"(i));
 main_slot=&work->main;__asm__("" : "+r"(main_slot));
 motion_buffer=work->bufferA;__asm__("" : "+r"(motion_buffer));
 firstPtr=&first.point;__asm__("" : : "r"(firstPtr));
 buffer_b=work->bufferB;__asm__("" : "+r"(buffer_b));
 fromPtr=&from;__asm__("" : "+r"(fromPtr));
 lastPtr=&last.point;__asm__("" : "+r"(lastPtr));
 do {register u32 next __asm__("r0");work->bindings[i]=-InitialBindings[i];next=i+1;__asm__("" : "+r"(next));i=(u8)next;} while(i<4);
 {register const Point *source_low __asm__("r0");register u32 source_offset __asm__("r0")=(u32)&((Work *)0)->source;
  register const Point *target_low __asm__("r1");__asm__("" : : "r"(source_offset));source_offset+=(u32)work;source_low=(const Point *)source_offset;
  source=source_low;__asm__("" : "+r"(source) : "r"(source_low));
  {register u32 target_offset __asm__("r1")=(u32)&((Work *)0)->target;__asm__("" : : "r"(target_offset));target_offset+=(u32)work;target_low=(const Point *)target_offset;}target=target_low;
  __asm__("" : "+r"(target) : "r"(source_low), "r"(target_low));
  dx=(u32)target_low->x-source_low->x;}
 {register const Point *target_yz __asm__("r2")=target;
  register const Point *source_yz __asm__("r3");
  __asm__("" : "+r"(target_yz));dy=target_yz->y;__asm__("" : "+r"(dy));
  source_yz=source;__asm__("" : "+r"(source_yz));
  dy=(u16)(dy-source_yz->y);dz=(u32)target_yz->z-source_yz->z;}
 {register s32 sx __asm__("r1");register s32 sz __asm__("r0");
  register u32 xs __asm__("r2");register u32 zs __asm__("r3");register u32 z_result __asm__("r0");register u32 sum __asm__("r1");
  sx=(s16)dx;__asm__("" : "+r"(sx), "+r"(dy));
  xs=(u32)(sx*sx);__asm__("" : "+r"(xs));sum=xs;__asm__("" : "+r"(sum));
  sz=(s16)dz;__asm__("" : "+r"(sz));zs=(u32)(sz*sz);__asm__("" : "+r"(zs));
  z_result=zs;__asm__("" : "+r"(z_result));sum+=z_result;__asm__("" : "+r"(sum));sum<<=8;__asm__("" : "+r"(sum));
  flat=(u16)Root(sum)>>4;}
 {register u32 flat_sq __asm__("r1")=flat*flat;
  __asm__("" : "+r"(flat_sq));
  dy=(u32)(s32)(s16)dy;__asm__("" : "+r"(dy));
  flat_sq+=(u32)((s32)dy*(s32)dy);__asm__("" : "+r"(flat_sq));
  flat_sq<<=8;__asm__("" : "+r"(flat_sq));
  {register u32 quotient __asm__("r0");register u32 bias __asm__("r4");
   quotient=(u32)Divide((u16)Root(flat_sq)>>4,5);quotient<<=24;__asm__("" : "+r"(quotient));
   bias=DURATION_BIAS_SHIFTED;__asm__("" : "+r"(bias));
   duration=(quotient+bias)>>24;}}
 if(duration<=2)duration=3;if(duration>59)duration=59;zero=0;__asm__("" : "+r"(zero));work->timing=duration;
 high_mask=0xffff0000u;__asm__("" : "+r"(high_mask));
 {u32 first_y=(u32)(u16)(source->y+56)<<16;
  {register u32 mask_definition __asm__("r2")=0xffffu;__asm__("" : "+r"(mask_definition));xy_mask=mask_definition;}
  first.words.xy=(u32)source->x|first_y;}
 {register u32 z __asm__("r1");register u32 prior __asm__("r0");
  register const Point *source_z __asm__("r3")=source;
  __asm__("" : "+r"(source_z));
  z=source_z->z;
  /* This real initialized point address is consumed after the source
   * halfword is defined. A dependent address keeps the ordered prior-word
   * read after that definition, without claiming a memory clobber. */
  __asm__("" : "+r"(firstPtr) : "r"(z));
  prior=*(u32 *)((u8 *)firstPtr+4);
  *(u32 *)((u8 *)firstPtr+4)=(prior&high_mask)|z;}
 work->motionA=Motion(main_slot,firstPtr,firstPtr,64,48,(void *)zero,motion_buffer,(void *)zero,1,node);
 timing=work->timing;/* Native timing word lives in IP until the actual Motion stack argument. */__asm__("" : "+r"(timing));orientation=(u8)work->orientation;buffer_c=work->bufferC;__asm__("" : "+r"(buffer_c));motion_buffer=work->bufferD;__asm__("" : "+r"(motion_buffer));{OffsetTable offsets;const u8 *copy_cursor=(const u8 *)&Offsets;offsets.copy.first=*(const OffsetCopyPrefix *)copy_cursor;copy_cursor+=sizeof(OffsetCopyPrefix);offsets.copy.tail=*(const u32 *)copy_cursor;
 fromPtr->x=offsets.values[orientation].x+source->x;fromPtr->y=source->y+48;fromPtr->z=offsets.values[orientation].z+source->z;}
 {register const Point *target_end __asm__("r2")=target;
  register u32 x __asm__("r1");register u32 prior __asm__("r0");
  register u32 merged __asm__("r0");register u32 y __asm__("r1");
  __asm__("" : "+r"(target_end));
  x=target_end->x;
  /* Observe the actual normalized X word before reading the old XY word.
   * The following merge consumes both; no pointer or memory effect is
   * invented to order these real producers. */
  __asm__("" : "+r"(x));
  prior=last.words.xy;
  merged=(prior&high_mask)|x;__asm__("" : "+r"(merged));
  y=(u32)(u16)(target_end->y+24)<<16;__asm__("" : "+r"(y));
  merged&=xy_mask;merged|=y;last.words.xy=merged;
  {register StackPoint *last_write __asm__("r6");
   register u32 z __asm__("r1");register u32 old_z __asm__("r0");
   z=target_end->z;
   __asm__("" : "+r"(z));
   last_write=lastPtr;
   /* Native acquires this real point pointer after reading source Z. */
   __asm__("" : "+r"(last_write) : "r"(z));
   old_z=*(u32 *)((u8 *)last_write+4);
   *(u32 *)((u8 *)last_write+4)=(old_z&high_mask)|z;}}
 work->motionB=Motion(main_slot,fromPtr,lastPtr,48,timing,buffer_b,buffer_c,motion_buffer,zero,node);++event->phase;
 }break;}
 case 257:if((u8)Started(work->motionA)&&(u8)Started(work->motionB)){u8 i;for(i=0;i<4;++i)Attach(work->motionA,&work->children[i],InitialBindings[i]);ActorMode(work->actor,140);work->counter=16;++event->phase;}break;
 case 258:if(!--work->counter){Stop(work->motionA);Visible(work->main,1);work->effect=Aux(data_0839EFB4,2,4,0,node);++event->phase;}break;
 case 259:UpdateModels(work);if((u8)Complete(work->motionA)){Flag(work->main,1);++event->phase;}break;
 case 260:{void *motion;UpdateModels(work);motion=Tick(work->motionA);work->motionA=motion;
 if(!motion){work->signalTask=Begin(work->record,0,152,1,&work->signal,data_0839EFB0,0,(u32)motion,node);
 InitTween(&work->a,0,16,12);InitTween(&work->b,(s16)(work->source.y+56),(s16)(work->source.y+44),12);InitTween(&work->c,0,16,12);++event->phase;}break;}
 case 261:{s16 x,y,z;u8 angle;
 Step(&work->a);Step(&work->b);Step(&work->c);ReadPosition(work->main,&x,&y,&z);
 switch(work->orientation){case 0:z=work->source.z-work->a.value;break;case 1:{
 register const u16 *source_component __asm__("r1")=&work->source.x;
 register u32 active_value __asm__("r0");
 /* Original forms the source address, reads the active tween, then
  * consumes the source halfword. Both are real simultaneous inputs. */
 __asm__("" : "+r"(source_component));
 active_value=work->a.value;
 __asm__("" : "+r"(active_value), "+r"(source_component));
 x=active_value+*source_component;
 break;}case 2:{
 register const u16 *source_component __asm__("r1")=&work->source.z;
 register u32 active_value __asm__("r0");
 __asm__("" : "+r"(source_component));
 active_value=work->a.value;
 __asm__("" : "+r"(active_value), "+r"(source_component));
 z=active_value+*source_component;
 break;}case 3:x=work->source.x-work->a.value;break;}
 y=work->b.value;Position(work->main,x,y,z);angle=work->c.bytes[0];if(work->orientation<=1){register u32 in __asm__("r3")=angle;register u32 out __asm__("r0");out=~in;/* Original full-word complement survives until its real +1 consumer. */__asm__("" : "+r"(out));out+=1;angle=(u8)out;}Transform(work->main,256,256,angle<<8);
 if((u8)Done(&work->a)){InitTween(&work->a,16,0,12);InitTween(&work->b,(s16)(work->source.y+44),(s16)(work->source.y+56),12);InitTween(&work->c,16,0,12);work->counter=12;++event->phase;}break;}
 case 262:
 if(!(u8)Done(&work->a)){s16 x,y,z;u8 angle;if(work->counter&&--work->counter)break;
 y=work->b.value;Step(&work->a);Step(&work->b);Step(&work->c);ReadPosition(work->main,&x,&y,&z);
 switch(work->orientation){case 0:z=work->source.z-work->a.value;break;case 1:{
 register const u16 *source_component __asm__("r1")=&work->source.x;
 register u32 active_value __asm__("r0");
 __asm__("" : "+r"(source_component));
 active_value=work->a.value;
 __asm__("" : "+r"(active_value), "+r"(source_component));
 x=active_value+*source_component;
 break;}case 2:{
 register const u16 *source_component __asm__("r1")=&work->source.z;
 register u32 active_value __asm__("r0");
 __asm__("" : "+r"(source_component));
 active_value=work->a.value;
 __asm__("" : "+r"(active_value), "+r"(source_component));
 z=active_value+*source_component;
 break;}case 3:x=work->source.x-work->a.value;break;}
 y=work->b.value;Position(work->main,x,y,z);angle=work->c.bytes[0];if(work->orientation<=1){register u32 in __asm__("r3")=angle;register u32 out __asm__("r0");out=~in;/* Original full-word complement survives until its real +1 consumer. */__asm__("" : "+r"(out));out+=1;angle=(u8)out;}Transform(work->main,256,256,angle<<8);}
 if(work->signal){u8 i;for(i=0;i<4;++i)Attach(work->motionB,&work->children[i],ReturnBindings[i]);Flag(work->main,0);Active(work->main,0);Stop(work->motionB);UpdateRecord(RecordPart(work->record,0),0);++event->phase;}break;
 case 263:if((u8)Complete(work->motionB)){if(!(u8)RecordMode(work->record,0))*work->shared=2;else *work->shared=1;++event->phase;}break;
 case 264:{void *motion=Tick(work->motionB);work->motionB=motion;if(!motion){Destroy(work->main);work->main=motion;DestroyChildren(work->children,4);event->phase=2;}break;}
 }return 0;
}
