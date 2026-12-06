#include "abi/interfaces/08105930_repeated_actor.h"
u32 AdvanceRepeatedActorSequence(TaskNode *,ActorEvent *,RepeatedActorWork *)
 __asm__("OriginalRegisteredActionQuestion_00105930");
u32 AdvanceRepeatedActorSequence(TaskNode *parent,ActorEvent *event,RepeatedActorWork *work)
{
 u16 selectors[4];
 ActorEvent leading_event;
 ActorEvent repeated_event;
 int state=event->state;
 switch(state) {
 case 0: {
  u16 mode;
  void *source;
  u32 parameter,enabled;
  const u8 *record;
  register const u8 *palette __asm__("r0");
  register const u8 *selector_base __asm__("r2");
  u32 selector_offset;
  const u8 *selector_address;
  work->variant=(u8)event->selector+17;
  mode=event->mode;
  work->mode=mode;
  source=event->source;
  work->source=source;
  parameter=4;
  if((u8)mode!=0) parameter=0;
  work->initial=CreateInitialSequence(source,InitialSequenceData,parameter,0,state,parent);
  record=VariantPaletteRecords[work->variant];
  enabled=1;
  CopyCountedPaletteGroupsToShadow(record,6,0,0,enabled);
  if(work->variant!=6) palette=DefaultObjectPalette;
  else palette=SpecialObjectPalette;
  /* Actual initialized first argument remains R0 through the fresh selector load. */
  __asm__("" : "+r"(palette));
  selector_base=PaletteSelectors;
  /* Original ROM base is defined before the fresh byte index; dies at the load. */
  __asm__("" : "+r"(selector_base));
  selector_offset=work->variant;
  selector_address=(const u8 *)(selector_offset+(u32)selector_base);
  CopyCountedPaletteGroupsToShadow(palette,8,1,*selector_address,enabled);
  break;
 }
 case 1:
  AdvanceCurrentSequenceState();
  break;
 case 256: {
  TaskNode *child=PollInitialSequence(work->initial);
  work->initial=child;
  if(child!=0) break;
  {
   void *source=work->source;
   u32 variant=work->variant;
   u32 twice=variant<<1;
   u32 four=variant<<2;
   u32 row_offset=(four+twice)<<2;
   work->initial=CreateInitialSequence(source,FollowupSequences+row_offset,
                                      2,7,(u32)child,parent);
  }
  event->state++;
  break;
 }
 case 257: {
  TaskNode *child=PollInitialSequence(work->initial);
  u8 mode;
  void *nested;
  work->initial=child;
  if(child!=0) break;
  mode=work->mode;
  if(mode!=0) {
   work->count=CountSourceTargets(work->source);
   work->ready=1;
   event->state=263;
   break;
  }
  nested=GetRecordNestedPointer(work->source);
  work->nested=nested;
  ConfigureNestedTransition(nested,60);
  work->ready_child=CreateReadyTransition(work->nested,&work->ready,2,-1,mode,mode,mode,parent);
  event->state++;
  break;
 }
 case 258:
  if(work->ready==0) break;
  ReadNestedCoordinates(work->nested,&work->x,&work->y);
  work->positioned=CreatePositionedDefinitionTask((s16)work->x,(s16)work->y,0,1,
                           3,&work->sprite,PositionedData,parent);
  work->secondary=CreateSecondarySequence(SecondaryData,2,4,0,parent);
  event->state++;
  break;
 case 259: {
  TaskNode *child;
  u8 variant;
  u16 value;
  SequenceDescriptor *descriptor;
  u16 *code;
  register u32 code_value __asm__("r0");
  CopyBytes(selectors,DescriptorSelectors,8);
  child=PollPositionedDefinition(work->positioned);
  work->positioned=child;
  if(child!=0) break;
  variant=4;
  work->property_flag=(u32)child;
  if((u8)ReadSourceProperty(work->source,16)!=0) {
   variant=3;
   work->property_flag=1;
  }
  value=ReadUnitField(ReadNestedUnitIndex(work->nested),21);
  descriptor=&work->descriptor;
  code=&work->descriptor.code;
  while(value>10) value-=10;
  if(value==3 || value==5 || value==7) variant+=2;
  work->sprite=CreateSpriteDefinition(SpriteResource,variant,(s16)work->x,(s16)work->y,
                                      0x37F,6,1,0);
  InitializeDescriptor(descriptor,8);
  descriptor->selector=selectors[variant-3];
  code_value=298;
  /* This initialized value is immediately consumed by the real halfword store. */
  __asm__("" : "+r"(code_value));
  *code=code_value;
  work->descriptor_sequence=CreateSecondarySequence(descriptor,1,4,0,parent);
  if((u8)(variant-5)<=1)
   work->optional_secondary=CreateSecondarySequence(OptionalSecondaryData,5,4,0,parent);
  event->state++;
  break;
 }
 case 260: {
  void *sprite=PollSpriteDefinition(work->sprite);
  work->sprite=sprite;
  if(sprite!=0) break;
  if(work->property_flag==0) SetDefinitionMode(2,0);
  else SetDefinitionMode(1,0);
  event->state++;
  break;
 }
 case 261: {
  u8 readiness=QueryDefinitionReadiness();
  if(readiness!=0) break;
  /* Only the original selector field is written in this distinct event. */
  leading_event.selector=work->variant;
  work->leading=CreateOppositePhaseTask(LeadingActorCallback,24,&leading_event,parent);
  ReleaseReadyTransition(work->ready_child);
  work->ready_child=(void *)(u32)readiness;
  work->counter=120;
  event->state++;
  break;
 }
 case 262: {
  u32 remaining=work->counter-1;
  work->counter=remaining;
  if((u16)remaining!=0) break;
  work->ready=1;
  {
   u32 count=CheckSourceStage(work->source,4);
   work->count=count;
   if((u8)count==0) event->state=264;
   else event->state++;
  }
  break;
 }
 case 263: {
  TaskNode **children=work->children;
  int ready;
  u32 slot,occupied;
  u16 counter;
  PollAndReleaseSequenceArray(children,2);
  ready=0;
  if(work->ready!=0) {work->ready=0;ready=1;}
  if(!ready) break;
  occupied=(u32)children[0];
  /* Native unsigned nonzero normalization has no conditional CFG edge. */
  slot=((0U-occupied)|occupied)>>31;
  repeated_event.selector=work->variant;
  counter=work->counter;
  repeated_event.mode=counter;
  repeated_event.source=ReadSequenceTarget(work->source,(u8)counter);
  repeated_event.output=&work->ready;
  children[slot]=CreateOppositePhaseTask(RepeatedActorCallback,64,&repeated_event,parent);
  {
   u32 next=work->counter+1;
   work->counter=next;
   if((u16)next==work->count) event->state++;
  }
  break;
 }
 case 264: {
  TaskNode *child=PollAndReleaseChild(work->leading);
  work->leading=child;
  if(child!=0) break;
  if((u8)PollAndReleaseSequenceArray(work->children,2)!=0) event->state=2;
  break;
 }
 }
 return 0;
}


/* Existing original typed interwork trampoline; no emitted instructions. */
