#include "abi/interfaces/0810533c_target_palette.h"

u32 AdvanceTargetPropertyPaletteSequence(TaskNode *,PaletteSequenceEvent *,TargetPaletteWork *)
 __asm__("OriginalRegisteredActionQuestion_0010533C");

u32 AdvanceTargetPropertyPaletteSequence(TaskNode *parent,PaletteSequenceEvent *event,
                                       TargetPaletteWork *work)
{
 u8 parameters[5];
 u16 state=event->state;
 switch(state) {
 case 0: {
  u16 mode;
  void *source;
  u32 parameter,enabled;
  const u8 *const *records;
  const u8 *record;
  CopyBytes(parameters,InitialGroupParameters,5);
  work->variant=event->selector_low+22;
  mode=event->mode;
  work->mode=mode;
  source=event->source;
  work->source=source;
  parameter=2;
  if((u8)mode!=0) parameter=0;
  work->initial=CreateInitialSequence(source,InitialSequenceData,parameter,0,state,parent);
  records=VariantPaletteRecords;
  record=records[work->variant];
  enabled=1;
  CopyCountedPaletteGroupsToShadow(record,6,0,0,enabled);
  CopyCountedPaletteGroupsToShadow(records[work->variant],7,0,0,enabled);
  CopyCountedPaletteGroupsToShadow(records[work->variant],8,0,0,enabled);
  CopyCountedPaletteGroupsToShadow(FixedObjectPaletteRecord,6,1,
                                 parameters[work->variant],enabled);
  break;
 }
 case 1:
  AdvanceCurrentSequenceState();
  break;
 case 256: {
  TaskNode *child=PollInitialSequence(work->initial);
  u8 unavailable;
  work->initial=child;
  if(child!=0) break;
  unavailable=ReadSourceUnavailable(work->source);
  if(unavailable!=0) {event->state=2;break;}
  work->ready_sequence=CreateActorReadySequence(work->source,&work->actor_context,
                  0x8007,2,&work->ready,ReadySequenceData,5,unavailable,parent);
  event->state++;
  break;
 }
 case 257:
  if(work->ready==0) break;
  QueryRecordPositionBoundary(work->source);
  work->timer=24;
  event->state++;
  /* Original returns here; the countdown starts on the next invocation. */
  break;
 case 258: {
  void *target;
  u32 mask;
  register u32 flags __asm__("r1");
  u8 index;
  TaskNode **children;
  const void *const *palette_rows;
  if(work->timer!=0) {
   u32 remaining=work->timer-1;
   work->timer=remaining;
   if((u16)remaining!=0) break;
  }
  if((u8)QueryDefinitionReadiness()!=0) break;
  if((u8)CheckSourceStage(work->source,0)==0) {event->state=2;break;}
  target=ReadSequenceTarget(work->source,0);
  work->target=target;
  /* This return intentionally replaces the earlier ready OUT in the same slot. */
  work->actor_context=ProjectActorWithDefaultTransition(target,&work->x,&work->y,0);
  ConfigureDefinitionCoordinates(0,2,0,(s16)work->x,(s16)work->y);
  work->display_resource=CreateDefinitionResource(0,DisplayResourceRecord,0x3CB,6);
  mask=ReadDisplayHighBitMask(2);
  flags=DisplayShadowControl;
  flags|=mask;
  __asm__("" : "+r"(flags));
  DisplayShadowControl=flags;
  work->authored=CreateAuthoredSequence(AuthoredSequenceData,parent);
  index=0;
  children=work->palettes;
  palette_rows=VariantPaletteSequences;
  do {
   u32 byte_offset=(u32)index*4;
   u32 row_offset=(u32)work->variant*12;
   const void *sequence=*(const void *const *)((const u8 *)palette_rows+
                                            (byte_offset+row_offset));
   TaskNode *palette=CreateDefinitionPaletteTask(sequence,parent);
   /* The numeric offset survives the call; the destination address is formed now. */
   *(TaskNode **)((u8 *)children+byte_offset)=palette;
   index++;
  } while(index<=2);
  work->secondary=CreateSecondarySequence(SecondaryStartData,1,4,0,parent);
  event->state++;
  break;
 }
 case 259: {
  TaskNode *authored;
  void *resource;
  u32 mask,duration;
  u32 flags;
  CopyBytes(parameters,PropertySelectors,5);
  authored=PollAuthoredSequence(work->authored);
  work->authored=authored;
  if(authored!=0) break;
  if((u8)PollStageHandleArray(work->palettes,3)==0) break;
  resource=PollDefinitionResource(work->display_resource,0);
  work->display_resource=resource;
  if(resource!=0) break;
  mask=ReadDisplayHighBitMask(2);
  flags=DisplayShadowControl;
  flags&=~mask;
  DisplayShadowControl=flags;
  duration=0;
  if((u8)ReadRecordPropertyLowByte(work->target,parameters[work->variant])!=0) {
   duration=40;
   work->positioned=CreatePositionedDefinitionTask((s16)work->x,(s16)work->y,0,1,
                 1,&work->positioned_output,PositionedSequences[work->variant],parent);
   work->secondary=CreateSecondarySequence(SecondaryImpactData,1,4,0,parent);
  }
  work->target_sequence=CreateTargetSequence(work->target,
                  TargetSequences+20*work->variant,12,duration,12,parent,duration);
  event->state++;
  break;
 }
 case 260: {
  TaskNode *child=PollPositionedDefinition(work->positioned);
  void *target;
  work->positioned=child;
  if(child!=0) break;
  target=PollTargetSequence(work->target_sequence);
  work->target_sequence=target;
  if(target!=0) break;
  event->state=2;
  break;
 }
 }
 return 0;
}
