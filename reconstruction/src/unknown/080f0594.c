typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;typedef struct TaskNode TaskNode;
struct SequenceEvent {u16 phase,unknown02;void *owner;u8 unknown08[12];s16 definition;u16 variant;u8 unknown18[4];};
struct ChildEvent {u32 unknown00;void *record;u8 unknown08[12];u16 ordinal;u8 unknown16[6];};
struct SequenceWork {u8 count,ordinal,delay,variant;TaskNode *children[2],*opening;void *owner;};
extern TaskNode * CreateDefinitionEffectTask(void *,const void *,u8,u32,const void *,TaskNode *);
extern void FinishDefinitionSequence(void);
extern TaskNode * PollDefinitionEffectTask(TaskNode *);
extern u32 CountDefinitionTargets(void *,u16);
extern u32 PollDefinitionTaskArray(TaskNode **,u16);
extern void * GetDefinitionTargetRecord(void *,u32);
extern TaskNode * CreateDefinitionTask(const void *,u16,const void *,TaskNode *);
extern const u8 gOpeningSequence[],gChildEntry[];

typedef char WorkSize[sizeof(struct SequenceWork)==20?1:-1];
typedef char ChildSize[sizeof(struct ChildEvent)==28?1:-1];
s32 AdvanceAuthoredPairedTargetSequence(TaskNode *,struct SequenceEvent *,struct SequenceWork *) __asm__("OriginalActionCallback_000F0594");
s32 AdvanceAuthoredPairedTargetSequence(TaskNode *input_parent,struct SequenceEvent *input_event,struct SequenceWork *input_work)
{
 register TaskNode *parent __asm__("r8")=input_parent;
 register struct SequenceEvent *event __asm__("r6")=input_event;
 register struct SequenceWork *work __asm__("r5")=input_work;
 register u32 phase __asm__("r3");
 struct ChildEvent child;
 __asm__("" : "+r"(parent), "+r"(event), "+r"(work));
 phase=event->phase;__asm__("" : "+r"(phase));
 switch((s32)phase) {
 case 0: {
  register void *owner __asm__("r4");
  u16 variant;u32 count;
  variant=event->variant;work->variant=variant;
  owner=event->owner;__asm__("" : "+r"(owner));work->owner=owner;
  count=3;if((u8)variant!=0)count=0;
  /* The phase snapshot is the actual initialized zero fifth outgoing word. */
  work->opening=CreateDefinitionEffectTask(owner,gOpeningSequence,count,1,(const void *)phase,parent);
  break;
 }
 case 1:FinishDefinitionSequence();break;
 case 256: {
  u32 count;
  work->opening=PollDefinitionEffectTask(work->opening);if(work->opening!=0)break;
  count=CountDefinitionTargets(work->owner,0);work->count=count;
  if((u8)count==0)event->phase=2;
  else {work->delay=1;++event->phase;}
  break;
 }
 case 257: {
  TaskNode **children=work->children;
  register u32 working __asm__("r4");
  u32 pointer_snapshot,ordinal,shifted_ordinal;TaskNode *created;
  PollDefinitionTaskArray(children,2);
  if(--work->delay!=0)break;
  pointer_snapshot=(u32)work->children[0];working=0U-pointer_snapshot;
  __asm__("" : "+r"(working));working|=pointer_snapshot;working>>=31;
  child.ordinal=work->ordinal;
  child.record=GetDefinitionTargetRecord(work->owner,work->ordinal);
  created=CreateDefinitionTask(gChildEntry,44,&child,parent);
  /* Actual surviving slot becomes the full destination after construction. */
  working<<=2;working=(u32)((u8 *)children+working);*(TaskNode **)working=created;
  work->delay=40;
  ordinal=work->ordinal+1;work->ordinal=ordinal;
  shifted_ordinal=ordinal<<24;__asm__("" : "+r"(shifted_ordinal));
  if((shifted_ordinal>>24)==work->count)++event->phase;
  break;
 }
 case 258:
  if((u8)PollDefinitionTaskArray(work->children,2)!=0)event->phase=2;
  break;
 }
 return 0;
}
