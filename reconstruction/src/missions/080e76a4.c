typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;typedef struct TaskNode TaskNode;
struct CoordinateCurve {s32 from_x,from_y,to_x,to_y,sign_x,sign_y;u32 delta_x,delta_y;s32 error,half_delta_y;u32 full_delta_y;};
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];s16 definition;u16 variant;u8 unknown18[4];};
struct ChildEvent {u32 unknown00;void *record;u8 unknown08[12];u16 ordinal;u8 unknown16[6];};
struct SequenceWork {s16 x,y;u8 kind,variant,count,ordinal,delay,palette_step;u8 unknown0a[2];struct CoordinateCurve curve;TaskNode *children[2];u8 positioned_output[12];TaskNode *positioned,*auxiliary,*palettes[5],*last_palette,*opening;void *owner;TaskNode *stage;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern void CopyCountedPaletteGroupsToShadow(const void *,u32,u32,u32,u32);
extern u32 CountDefinitionTargets(void *,u16);
extern void InitializeCoordinateCurve(struct CoordinateCurve *,s32,s32,s32,s32);
extern void AdvanceCoordinateCurve(struct CoordinateCurve *);
extern void ConfigureDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern void ConfigureDefinitionResourceShape(const void *,u8,s32,s32,s32,s32,u32);
extern TaskNode * CreateDefinitionPaletteTask(const void *,TaskNode *);
extern TaskNode * CreateDefinitionAuxiliaryTask(const void *,TaskNode *);
extern void MergeDisplayShadowControlByte(u8);
extern TaskNode * CreateDefinitionStageTask(const void *,u8,u16,u8,TaskNode *);
extern u32 PollDefinitionPaletteArray(TaskNode **,u16);
extern void SetDefinitionPaletteHalfword(TaskNode *,u16);
extern TaskNode * PollDefinitionAuxiliary(TaskNode *);
extern void ReleaseDefinitionPaletteArray(TaskNode **,u16);
extern u32 ReadDisplayHighMaskWord(u8);
extern void PlaceDefinitionResource(const void *,u32,u32,s32,s32,u32);
extern void SetDefinitionAuxiliaryBytes(TaskNode *,u8,u8);
extern TaskNode * CreatePositionedDefinitionTask(s32,s32,s32,u8,u32,void *,const void *,TaskNode *);
extern TaskNode * PollDefinitionPalette(TaskNode *);
extern TaskNode * PollAndReleasePositionedDefinitionTask(TaskNode *);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void * GetDefinitionTargetRecord(void *,u32);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern u16 DisplayHalfwordsView[] __asm__("Import_080E76A4_DisplayHalfwords");
extern const u8 gOpeningSequence[],gSpecialPalette6[],gSpecialPalette7[],gResource0[],gResource1[],gPaletteNormal0[],gPaletteSpecial0[],gAuxiliary0[],gStageSequence[],gLastPaletteNormal[],gLastPaletteSpecial[],gFinalPaletteNormal[],gFinalPaletteSpecial[],gPaletteNormal1[],gPaletteSpecial1[],gAuxiliary1[],gPositionSequence[],gChildEntry[];
extern const s16 gResourceScales[];
typedef char WorkSize[sizeof(struct SequenceWork)==120?1:-1];
typedef char CurveSize[sizeof(struct CoordinateCurve)==44?1:-1];
typedef char ChildSize[sizeof(struct ChildEvent)==28?1:-1];
/* Mixed: preserve the original operand order of this real slot address. */
static __inline__ TaskNode *ReadPaletteSlotAtOriginalAddress(TaskNode **base,u32 slot)
{
 register u32 address __asm__("r0")=slot<<2;
 __asm__("add %0,%1,%0" : "+l"(address) : "l"(base) : "cc");
 return *(TaskNode **)address;
}
s32 AdvanceAuthoredStagedPaletteTargetSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000E76A4");
s32 AdvanceAuthoredStagedPaletteTargetSequence(TaskNode *input_parent,struct SequenceEvent *input_event,struct SequenceWork *input_work)
{
 TaskNode *parent=input_parent;
 struct SequenceEvent *phase_source=input_event;
 register struct SequenceEvent *event __asm__("r8")=input_event;
 register struct SequenceWork *work __asm__("r5")=input_work;
 register u32 phase __asm__("r3");
 struct ChildEvent child;
 __asm__("" : "+r"(parent), "+r"(event), "+r"(work));
 phase=phase_source->phase;__asm__("" : "+r"(phase));
 switch((s32)phase) {
 case 0: {
  register void *owner __asm__("r4");
  register struct SequenceEvent *capture __asm__("r6");
  u32 count;u16 variant;
  work->kind=phase;
  if(event->definition==312)work->kind=1;
  capture=event;__asm__("" : "+r"(capture));
  variant=capture->variant;work->variant=variant;
  owner=capture->owner;__asm__("" : "+r"(owner));work->owner=owner;
  count=7;if((u8)variant!=0)count=0;
  /* Phase R3 is the real initialized zero transported as the fifth word. */
  work->opening=CreateDefinitionEffectTask(owner,gOpeningSequence,count,1,(const void *)phase,parent);
  break;
 }
 case 1:FinishDefinitionSequence();break;
 case 256: {
  register u32 kind __asm__("r4");
  register u32 variant __asm__("r6");
  register const void *palette __asm__("r0");
  register const void *resource __asm__("r4");
  s32 shape_x,shape_y;
  work->opening=PollDefinitionEffectTask(work->opening);if(work->opening!=0)break;
  kind=work->kind;__asm__("" : "+r"(kind));
  if(kind==1){
   CopyCountedPaletteGroupsToShadow(gSpecialPalette6,6,1,1,kind);
   CopyCountedPaletteGroupsToShadow(gSpecialPalette7,7,1,1,kind);
  }
  variant=work->variant;__asm__("" : "+r"(variant));
  if(variant!=0){
   register u32 next_phase __asm__("r0");
   work->delay=1;work->count=CountDefinitionTargets(work->owner,0);
   next_phase=259;__asm__("" : "+r"(next_phase));event->phase=next_phase;break;
  }
  work->x=120;work->y=80;
  InitializeCoordinateCurve(&work->curve,0,0,32768,150);
  resource=gResource0;__asm__("" : "+r"(resource));
  {
   register s32 call_x __asm__("r3");
   /* Mixed: the actual zero-index signed x read; r2 is defined here. */
   __asm__("mov r2,#0\n\tldsh %0,[%1,r2]" : "=l"(call_x)
           : "l"(work), "m"(work->x) : "r2", "cc");
   ConfigureDefinitionResource(resource,0,2,call_x,work->y,variant);
  }
  /* Two actual fresh ordinal reads feed two separate signed table reads.
     The volatile views are confined to these observed access sites. */
  shape_x=work->x;shape_y=work->y;
  ConfigureDefinitionResourceShape(resource,2,shape_x,shape_y,
    gResourceScales[*(volatile u8 *)&work->ordinal],
    gResourceScales[*(volatile u8 *)&work->ordinal],*(u16 *)&work->curve.from_x);
  if(work->kind==0){palette=gPaletteNormal0;__asm__("" : "+r"(palette));}
  else {palette=gPaletteSpecial0;__asm__("" : "+r"(palette));}
  work->palettes[0]=CreateDefinitionPaletteTask(palette,parent);
  work->palette_step=1;work->delay=27;
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliary0,parent);
  MergeDisplayShadowControlByte(1);
  work->stage=CreateDefinitionStageTask(gStageSequence,2,4,0,parent);
  if(work->kind==0){palette=gLastPaletteNormal;__asm__("" : "+r"(palette));}
  else {palette=gLastPaletteSpecial;__asm__("" : "+r"(palette));}
  work->last_palette=CreateDefinitionPaletteTask(palette,parent);
  {
   register struct SequenceEvent *update __asm__("r2")=event;
   __asm__("" : "+r"(update));++update->phase;
  }
  break;
 }
 case 257: {
  register TaskNode **base __asm__("r4")=work->palettes;
  register TaskNode **palettes __asm__("r6");
  register u32 slot __asm__("r4");
  register TaskNode *completed __asm__("r4");
  register const void *sequence __asm__("r0");
  u32 step,curve_ordinal;u32 mask;u16 *shadow;
  PollDefinitionPaletteArray(base,5);
  step=work->palette_step;
  __asm__("" : "+r"(base) : "r"(step));
  palettes=base;__asm__("" : "+r"(palettes));
  if(step<=6){
   u32 delay=work->delay;
   if(delay!=0 && (work->delay=(u8)(delay-1))==0){
   TaskNode *head,*created;
   register u32 kind __asm__("r2");
   register u32 offset __asm__("r2");TaskNode *volatile *cell;
   work->palette_step=step+1;work->delay=27;
   slot=0;__asm__("" : "+r"(slot));
   head=work->palettes[0];kind=work->kind;__asm__("" : "+r"(kind));
   if(head!=0){
    register TaskNode **scan_base __asm__("r1")=palettes;
    __asm__("" : "+r"(scan_base));
    do {
     register u32 next __asm__("r0")=slot+1;
     __asm__("" : "+r"(next));slot=(u8)next;
    }while(slot<=4 && ReadPaletteSlotAtOriginalAddress(scan_base,slot)!=0);
   }
   if(work->palette_step>5){
    if(kind==0){sequence=gFinalPaletteNormal;__asm__("" : "+r"(sequence));}
    else {sequence=gFinalPaletteSpecial;__asm__("" : "+r"(sequence));}
   }else{
    register u32 kind_projection __asm__("r0");
    /* Mixed: LOW8 zero test uses the actual R0 working projection. */
    __asm__("lsl %0,%1,#24" : "=l"(kind_projection) : "l"(kind) : "cc");
    if(kind_projection==0){sequence=gPaletteNormal0;__asm__("" : "+r"(sequence));}
    else {sequence=gPaletteSpecial0;__asm__("" : "+r"(sequence));}
   }
   created=CreateDefinitionPaletteTask(sequence,parent);
   offset=slot<<2;__asm__("" : "+r"(offset));
   /* Native can produce slot5: integer byte addressing retains the actual
      adjoining last_palette field instead of inventing a capacity guard. */
   cell=(TaskNode *volatile *)((u32)palettes+offset);*cell=created;
   __asm__("" : "+r"(palettes));
   {
    register TaskNode *volatile *reload_address __asm__("r0")=(TaskNode *volatile *)((u32)palettes+offset);
    __asm__("" : "+r"(reload_address));
    {
     register TaskNode *reloaded __asm__("r0")=*reload_address;
     __asm__("" : "+r"(reloaded));
     SetDefinitionPaletteHalfword(reloaded,work->palette_step+112);
    }
   }
   }
  }
  curve_ordinal=work->ordinal;
  if(curve_ordinal<=148){
   register const void *resource __asm__("r0");
   s32 shape_x,shape_y;
   work->ordinal=curve_ordinal+1;AdvanceCoordinateCurve(&work->curve);
   resource=gResource0;__asm__("" : "+r"(resource));
   shape_x=work->x;shape_y=work->y;
   ConfigureDefinitionResourceShape(resource,2,shape_x,shape_y,
     gResourceScales[*(volatile u8 *)&work->ordinal],
     gResourceScales[*(volatile u8 *)&work->ordinal],*(u16 *)&work->curve.from_x);
  }
  completed=PollDefinitionAuxiliary(work->auxiliary);__asm__("" : "+r"(completed));
  work->auxiliary=completed;if(completed!=0)break;
  ReleaseDefinitionPaletteArray(palettes,5);
  work->x=120;work->y=96;
  mask=ReadDisplayHighMaskWord(2);shadow=(u16 *)DisplayHalfwordsView;
  {
   register u32 previous __asm__("r1")=*shadow;
   __asm__("" : "+r"(previous));previous&=~mask;*shadow=previous;
  }
  PlaceDefinitionResource(gResource1,1,3,work->x,work->y,(u32)completed);
  MergeDisplayShadowControlByte(0);
  if(work->kind==0){sequence=gPaletteNormal1;__asm__("" : "+r"(sequence));}
  else {sequence=gPaletteSpecial1;__asm__("" : "+r"(sequence));}
  work->palettes[0]=CreateDefinitionPaletteTask(sequence,parent);
  work->auxiliary=CreateDefinitionAuxiliaryTask(gAuxiliary1,parent);
  SetDefinitionAuxiliaryBytes(work->auxiliary,12,255);
  work->positioned=CreatePositionedDefinitionTask(work->x,work->y,0,0,3,work->positioned_output,gPositionSequence,parent);
  {
   register struct SequenceEvent *update __asm__("r1")=event;
   __asm__("" : "+r"(update));++update->phase;
  }
  break;
 }
 case 258: {
  u32 mask,count;u16 *shadow;
  register u32 previous __asm__("r1");
  register u32 reset_zero __asm__("r3");
  work->palettes[0]=PollDefinitionPalette(work->palettes[0]);if(work->palettes[0]!=0)break;
  work->last_palette=PollDefinitionPalette(work->last_palette);if(work->last_palette!=0)break;
  work->auxiliary=PollDefinitionAuxiliary(work->auxiliary);if(work->auxiliary!=0)break;
  work->positioned=PollAndReleasePositionedDefinitionTask(work->positioned);if(work->positioned!=0)break;
  mask=ReadDisplayHighMaskWord(3);shadow=(u16 *)DisplayHalfwordsView;
  previous=*shadow;__asm__("" : "+r"(previous));previous&=~mask;
  reset_zero=0;__asm__("" : "+r"(reset_zero));*shadow=previous;
  work->delay=1;work->ordinal=reset_zero;
  count=CountDefinitionTargets(work->owner,0);work->count=count;
  if((u8)count==0){
   register u32 next_phase __asm__("r0")=260;
   register struct SequenceEvent *update __asm__("r2");
   __asm__("" : "+r"(next_phase));update=event;
   __asm__("" : "+r"(update));update->phase=next_phase;
  }else{
   register struct SequenceEvent *update __asm__("r3")=event;
   __asm__("" : "+r"(update));++update->phase;
  }
  break;
 }
 case 259: {
  register TaskNode **children __asm__("r6")=work->children;
  register u32 working __asm__("r4");
  u32 pointer_snapshot,ordinal,shifted_ordinal;TaskNode *created;
  __asm__("" : "+r"(children));PollDefinitionTaskArray(children,2);
  if(--work->delay!=0)break;
  pointer_snapshot=(u32)work->children[0];working=0U-pointer_snapshot;
  __asm__("" : "+r"(working));working|=pointer_snapshot;working>>=31;
  child.ordinal=work->ordinal;
  child.record=GetDefinitionTargetRecord(work->owner,*(volatile u8 *)&work->ordinal);
  created=CreateDefinitionTask(gChildEntry,32,&child,parent);
  working<<=2;
  /* Mixed: original base-plus-shifted-slot order, actual created-child store. */
  __asm__("add %0,%1,%0" : "+l"(working) : "l"(children) : "cc");
  *(TaskNode **)working=created;
  work->delay=40;
  ordinal=work->ordinal+1;work->ordinal=ordinal;shifted_ordinal=ordinal<<24;
  __asm__("" : "+r"(shifted_ordinal));
  if((shifted_ordinal>>24)==work->count){
   register struct SequenceEvent *update __asm__("r6")=event;
   __asm__("" : "+r"(update));++update->phase;
  }
  break;
 }
 case 260:
  if((u8)PollDefinitionTaskArray(work->children,2)!=0){
   register u32 next_phase __asm__("r0")=2;
   __asm__("" : "+r"(next_phase));event->phase=next_phase;
  }
  break;
 }
 return 0;
}
