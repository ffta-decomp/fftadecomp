typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct TaskNode TaskNode;
struct BatchedEvent {
    u16 phase,unknown02;
    void *record;
    u8 unknown08[12];
    u16 definition,variant;
    u8 unknown18[4];
};
struct BatchedWork {
    s16 x,y;
    u8 variant,ready,actor_mode,orientation,count,ordinal,delay,unknown11;
    void *unknown12;
    TaskNode *sequence,*timed_sequence;
    void *display_effect;
    TaskNode *filter,*children[4];
    void *actor,*record;
    TaskNode *initial,*actor_sequence,*secondary[4],*stage;
};
typedef char BatchedEventMustBe28[sizeof(struct BatchedEvent)==28?1:-1];
typedef char BatchedWorkMustBe84[sizeof(struct BatchedWork)==84?1:-1];
extern const u8 data_0839BED0[];
extern const u8 data_0894A370[];
extern const u8 data_0894ACE0[];
extern const u8 data_0894D69C[];
extern const u8 data_0839BED4[];
extern const u8 data_0839BEBC[];
extern const void *const BatchedInitialResources[2];
extern const u8 BatchedInitialCounts[2];
extern const void *const BatchedDisplayResources[2];
extern const u16 BatchedDisplaySizes[2];
extern const u8 BatchedDelaySource[5];
extern u16 BatchedDisplayFlags;
extern void *GetBatchedActor(void *);
extern u32 GetBatchedActorMode(void *);
extern TaskNode *CreateBatchedInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupBatchedInputs(void);
extern TaskNode *PollBatchedInitial(TaskNode *);
extern u32 CountBatchedDirectTargets(void *);
extern TaskNode *CreateBatchedActorSequence(void *,void **,u16,u8,u8 *,const void *,u8,u8,TaskNode *);
extern void *CopyBatchedDelayBytes(void *,const void *,u32);
extern void ProjectBatchedActor(void *,s16 *,s16 *);
extern void PositionBatchedDisplay(u32,u32,u32,s32,s32);
extern void *CreateBatchedDisplayEffect(u32,const void *,u16,u8);
extern void SetBatchedEffectOption(void *,u8);
extern u32 BatchedControlMask(u8);
extern TaskNode *CreateBatchedSequence(const void *,TaskNode *);
extern TaskNode *CreateBatchedTimedSequence(const void *,TaskNode *,u16);
extern TaskNode *CreateBatchedFilter(const void *,TaskNode *);
extern TaskNode *CreateBatchedStage(const void *,u8,u16,u16,TaskNode *);
extern u32 AuthorizeBatchedTargets(void *,u8,u16,TaskNode *);
extern void *GetBatchedTarget(void *,u8);
extern u32 BatchedPrimaryChild(TaskNode *,struct BatchedEvent *,void *);
extern TaskNode *CreateBatchedTask(u32 (*)(TaskNode *,struct BatchedEvent *,void *),u32,struct BatchedEvent *,TaskNode *);
extern void *PollBatchedDisplayEffect(void *,u8);
extern TaskNode *PollBatchedFilter(TaskNode *);
extern TaskNode *PollBatchedSequence(TaskNode *);
extern u32 PollBatchedChildren(TaskNode **,u32);
extern void AdvanceBatchedTarget(void *,u8);
extern u32 IsBatchedQueuePending(void);
extern TaskNode *CreateBatchedSecondary(void *,const void *,u8,u16,u32,TaskNode *,u8);
extern u32 IsBatchedActorFinished(void *);
extern TaskNode *PollBatchedSecondary(TaskNode *);

u32 OriginalActionCallback_000F7F70(TaskNode *,struct BatchedEvent *,struct BatchedWork *)
    ;
u32 OriginalActionCallback_000F7F70(TaskNode *task_argument,struct BatchedEvent *event_argument,
                                        struct BatchedWork *workspace)
{
    register TaskNode *entry_task __asm__("r9");
    TaskNode *task;
    register struct BatchedEvent *entry_event __asm__("r8");
    struct BatchedEvent *event;
    register struct BatchedWork *work __asm__("r4");
    register TaskNode *incoming_task __asm__("r0")=task_argument;
    register struct BatchedEvent *incoming_event __asm__("r1")=event_argument;
    register struct BatchedWork *incoming_work __asm__("r2")=workspace;
    struct BatchedEvent child_event;
    register s32 entry_phase __asm__("r5");
    s32 phase;
    u32 next_phase;
    register u16 *phase_destination __asm__("r1");
    /* The native entry captures its three actual arguments and phase together.
     * Every output is defined; the sole read is the incoming event halfword. */
    __asm__("mov %0, %4\n\tmov %1, %5\n\tadd %2, %6, #0\n\tldrh %3, [%5]"
            : "=h"(entry_task), "=h"(entry_event), "=l"(work), "=l"(entry_phase)
            : "l"(incoming_task), "l"(incoming_event), "l"(incoming_work),
              "m"(incoming_event->phase) : "cc");
    task=entry_task;
    event=entry_event;
    phase=entry_phase;
    switch(phase) {
    case 0: {
        u32 raw_mode;
        u8 mode,orientation,count;
        const u8 *count_source;
        work->variant=event->variant;
        work->record=event->record;
        raw_mode=GetBatchedActorMode(GetBatchedActor(work->record));
        work->actor_mode=raw_mode;
        mode=(u8)raw_mode;
        if(mode==0 || mode==3) work->orientation=phase;
        else work->orientation=1;
        count_source=BatchedInitialCounts;
        __asm__("" : : "r"(count_source));
        orientation=work->orientation;
        count=count_source[orientation];
        if(work->variant!=0) count=0;
        work->initial=CreateBatchedInitial(work->record,BatchedInitialResources[orientation],count,1,0,task);
        break;
    }
    case 1:
        CleanupBatchedInputs();
        break;
    case 256: {
        u32 variant;
        work->initial=PollBatchedInitial(work->initial);
        if(work->initial!=0) break;
        variant=work->variant;
        if(variant!=0) {
            work->count=CountBatchedDirectTargets(work->record);
            work->delay=1;
            next_phase=259;
            goto store_constant_phase;
        }
        work->actor_sequence=CreateBatchedActorSequence(work->record,&work->actor,52,1,
                                     &work->ready,data_0839BED0,variant,variant,task);
        {
            register u32 advanced_phase __asm__("r0");
            phase_destination=&event->phase;
            advanced_phase=*phase_destination+1;
            __asm__("" : "+r"(advanced_phase) : "r"(phase_destination));
            next_phase=advanced_phase;
        }
        goto store_phase;
    }
    case 257: {
        u8 delays[5];
        u8 orientation;
        u32 ordinal;
        u16 delay;
        u32 mask,initial_count;
        void *effect;
        register const void *const *display_sources __asm__("r1");
        CopyBatchedDelayBytes(delays,BatchedDelaySource,5);
        if(work->ready==0) break;
        ProjectBatchedActor(work->actor,&work->x,&work->y);
        {
            register s32 display_x __asm__("r3");
            register u32 x_offset __asm__("r2");
            /* Exact native signed coordinate read: the zero offset is real,
             * its definition and condition-code effect belong to this island. */
            __asm__("mov %1, #0\n\tldsh %0, [%2, %1]"
                    : "=l"(display_x), "=&l"(x_offset)
                    : "l"(work), "m"(work->x) : "cc");
            PositionBatchedDisplay(0,2,0,display_x,work->y);
        }
        display_sources=BatchedDisplayResources;
        __asm__("" : : "r"(display_sources));
        orientation=work->orientation;
        effect=CreateBatchedDisplayEffect(0,display_sources[orientation],
                                            BatchedDisplaySizes[orientation],6);
        work->display_effect=effect;
        if((u32)work->actor_mode>1) SetBatchedEffectOption(effect,1);
        mask=BatchedControlMask(2);
        {
            register u32 control __asm__("r1");
            control=BatchedDisplayFlags;
            __asm__("" : "+r"(control));
            control|=mask;
            BatchedDisplayFlags=control;
        }
        work->sequence=CreateBatchedSequence(data_0894A370,task);
        work->timed_sequence=CreateBatchedTimedSequence(data_0894ACE0,task,16);
        work->filter=CreateBatchedFilter(data_0894D69C,task);
        work->stage=CreateBatchedStage(data_0839BED4,1,4,0,task);
        work->count=AuthorizeBatchedTargets(work->record,0,30,task);
        initial_count=work->count;
        delay=delays[initial_count];
        ordinal=0;
        if(ordinal<initial_count) {
          do {
            TaskNode *child;
            child_event.definition=ordinal;
            child_event.variant=delay;
            child_event.record=GetBatchedTarget(work->record,ordinal);
            child=CreateBatchedTask(BatchedPrimaryChild,32,&child_event,task);
            work->children[ordinal]=child;
            delay+=10;
            {
                register u32 raw_next_ordinal __asm__("r0");
                /* The native full-word sum exists before byte normalization. */
                raw_next_ordinal=ordinal+1;
                __asm__("" : "+r"(raw_next_ordinal));
                ordinal=(u8)raw_next_ordinal;
            }
          } while(ordinal<work->count);
        }
        {
            register u32 advanced_phase __asm__("r0");
            phase_destination=&event->phase;
            advanced_phase=*phase_destination+1;
            __asm__("" : "+r"(advanced_phase) : "r"(phase_destination));
            next_phase=advanced_phase;
        }
        goto store_phase;
    }
    case 258: {
        u32 mask,raw_count;
        work->display_effect=PollBatchedDisplayEffect(work->display_effect,0);
        if(work->display_effect!=0) break;
        mask=BatchedControlMask(2);
        BatchedDisplayFlags&=~mask;
        work->filter=PollBatchedFilter(work->filter);
        if(work->filter!=0) break;
        work->sequence=PollBatchedSequence(work->sequence);
        if(work->sequence!=0) break;
        work->timed_sequence=PollBatchedSequence(work->timed_sequence);
        if(work->timed_sequence!=0) break;
        if((u8)PollBatchedChildren(&work->children[0],4)==0) break;
        raw_count=CountBatchedDirectTargets(work->record);
        work->count=raw_count;
        if((u8)raw_count==0) {
            register u32 terminal_phase __asm__("r0");
            register u16 *terminal_output __asm__("r2");
            terminal_phase=2;
            terminal_output=&event->phase;
            /* The native terminal STRH is independent of the common phase
             * tail. This real store replaces its former empty constraint. */
            __asm__("strh %1, %0" : "=m"(*terminal_output)
                    : "l"(terminal_phase), "l"(terminal_output));
            break;
        }
        work->delay=1;
        {
            register u32 advanced_phase __asm__("r0");
            phase_destination=&event->phase;
            advanced_phase=*phase_destination+1;
            __asm__("" : "+r"(advanced_phase) : "r"(phase_destination));
            next_phase=advanced_phase;
        }
        goto store_phase;
    }
    case 259:
        AdvanceBatchedTarget(work->record,work->ordinal);
        {
            register u16 *inline_phase __asm__("r2")=&event->phase;
            register u32 advanced __asm__("r0");
            /* Independent phase publication, not the common R1-store tail. */
            __asm__("ldrh %0, %1\n\tadd %0, #1\n\tstrh %0, %1"
                    : "=&l"(advanced), "+m"(*inline_phase)
                    : "l"(inline_phase) : "cc");
        }
        /* The original continues into phase260 during this invocation. */
    case 260: {
        register u32 bit __asm__("r3");
        u32 flags,remaining,raw_delay,raw_ordinal,next_ordinal,parity_ordinal;
        void *target;
        TaskNode *secondary;
        if((u8)IsBatchedQueuePending()!=0) break;
        raw_delay=(u32)work->delay-1;
        work->delay=raw_delay;
        remaining=(u8)raw_delay;
        if(remaining!=0) break;
        target=GetBatchedTarget(work->record,work->ordinal);
        {
            register u32 native_ordinal __asm__("r0");
            /* The callback-visible ordinal is loaded after GetBatchedTarget,
             * before defining the destructive parity mask, as in retail. */
            __asm__("ldrb %1, %2\n\tmov %0, #1\n\tand %0, %1"
                    : "=&l"(bit), "=&l"(native_ordinal)
                    : "m"(work->ordinal) : "cc");
        }
        flags=2;
        if(bit!=0) flags=4;
        secondary=CreateBatchedSecondary(target,data_0839BEBC,(u8)(12-bit),0,
                                         flags|8,task,remaining);
        work->secondary[work->ordinal]=secondary;
        work->delay=30;
        raw_ordinal=(u32)work->ordinal+1;
        work->ordinal=raw_ordinal;
        next_ordinal=(u8)raw_ordinal;
        if(next_ordinal!=work->count) {
            next_phase=259;
            goto store_constant_phase;
        }
        {
            register u16 *inline_phase __asm__("r2")=&event->phase;
            register u32 advanced __asm__("r0");
            /* Independent phase publication, not the common R1-store tail. */
            __asm__("ldrh %0, %1\n\tadd %0, #1\n\tstrh %0, %1"
                    : "=&l"(advanced), "+m"(*inline_phase)
                    : "l"(inline_phase) : "cc");
        }
        break;
    }
    case 261: {
        u32 complete,ordinal;
        TaskNode **secondary;
        if((u8)IsBatchedActorFinished(work->actor)==0) break;
        complete=1;
        ordinal=0;
        secondary=&work->secondary[0];
        do {
            TaskNode *child;
            TaskNode **slot;
            slot=(TaskNode **)((u32)secondary+(ordinal<<2));
            child=PollBatchedSecondary(*slot);
            *slot=child;
            if(child!=0) complete=0;
            ordinal=(u8)(ordinal+1);
        } while(ordinal<=3);
        if(complete==0) break;
        next_phase=2;
store_constant_phase:
        phase_destination=&event->phase;
store_phase:
        *phase_destination=next_phase;
        break;
    }
    }
    return 0;
}
