/* Retains worker6 C23 original-operation reconstruction; worker11 continuation
 * uses private typed linking and input-only real-consumer operands. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct StageEvent { u16 state,pad2; void *record,*source; u32 unknown12,unknown16; u16 type,subtype,unknown24,unknown26; };
struct StageState { u16 delay; u8 type,ready,subtype,variant; s16 x,y; u16 pad10; void *record,*sequence,*first,*second,*actor_child,*overlay,*unused36,*transition,*source; };
struct Offset4 { u16 pair[4][2]; };
struct Offset8 { u16 pair[8][2]; };
union SmallWork { struct Offset4 offsets; struct {u16 first,second;u32 word;} clear; };
struct Work { union SmallWork small; struct Offset8 large; };
typedef char StateSize[sizeof(struct StageState)==48?1:-1];
typedef char EventSize[sizeof(struct StageEvent)==28?1:-1];
typedef char WorkSize[sizeof(struct Work)==48?1:-1];
extern u32 ReadActorDirection(void*);
extern void ReadActorPosition(void*,u16*,u16*);
extern void SetActorAction(void*,u32);
extern void *CreateActorChild(void*,u32,u32,u32,u32,void*);
extern void SetFollowupDelay(void*,u32);
extern void *CreateTransition(void*,u8*,u32,u32,u32,u32,u32,void*);
extern void RestoreActorAction(void*);
extern void *PollActorChild(void*);
extern void ConfigureEffectBackground(const void*,u32,u32,int,int,u32);
extern void *CreateSequenceTask(const void*,void*);
extern void *CreateSecondaryTask(const void*,void*);
extern void *CreateOverlayTask(const void*,u32,u32,u32,void*);
extern u32 PollStageHandleArray(void**,u32);
extern void *PollSequenceTask(void*);
extern u32 GetDisplayShadowHighBitMask(u32);
extern void CpuSet(const void*,void*,u32);
extern void CpuFastSet(const void*,void*,u32);
extern const void *const gStageFourFirstDescriptors[];
extern const void *const gStageFourSecondDescriptors[];
extern const struct Offset4 data_08149C44, data_08149C74;
extern const struct Offset8 data_08149C54;
extern const u8 data_088F58E0[], data_0894D69C[], data_08395ADC[];
extern u16 data_03000940;
extern u8 data_03003920[];
u32 RemainingBand43_000E1A38(void *task_arg,struct StageEvent *event_arg,struct StageState *state_arg);
u32 RemainingBand43_000E1A38(void *task_arg,struct StageEvent *event_arg,struct StageState *state_arg)
{
    struct Work work;
    register void *task __asm__("r9")=task_arg;
    register struct StageEvent *event __asm__("r10")=event_arg;
    register struct StageState *state __asm__("r5")=state_arg;
    int phase;
    __asm__("" : "+r"(task), "+r"(event), "+r"(state));
    phase=event_arg->state;
    switch(phase) {
    case 0: {
        register struct StageEvent *initial __asm__("r1")=event;
        __asm__("" : "+r"(initial));
        state->type=initial->type;
        state->subtype=initial->subtype;
        state->record=initial->record;
        state->source=initial->source;
        break;
    }
    case 256: {
        register u32 direction __asm__("r4")=(u8)ReadActorDirection(state->record);
        __asm__("" : "+r"(direction));
        ReadActorPosition(state->record,(u16*)&state->x,(u16*)&state->y);
        if(state->type!=16) {
            switch(state->subtype) {
            case 0:
                SetActorAction(state->record,36);
                state->delay=20;
                state->variant=0;
                break;
            case 1: {
                register int signed_direction __asm__("r0")=(s8)direction;
                register u32 facing __asm__("r4");
                __asm__("" : "+r"(signed_direction));
                facing=1;
                __asm__("" : "+r"(facing));
                if(signed_direction<=1) facing=0;
                {
                    register void *child_record __asm__("r0")=state->record;
                    register u32 facing_argument __asm__("r2")=facing;
                    register u32 child_zero __asm__("r4");
                    register void *child_parent __asm__("r3");
                    /* Capture the consumed facing before R4 becomes the zero
                     * shared by the outgoing word and post-call byte store. */
                    __asm__("" : "+r"(child_record), "+r"(facing_argument));
                    child_zero=0;
                    __asm__("" : "+r"(child_zero));
                    state->actor_child=CreateActorChild(child_record,5,facing_argument,4,child_zero,({ child_parent=task; __asm__("" : "+r"(child_parent)); child_parent; }));
                    SetFollowupDelay(state->actor_child,36);
                    state->variant=child_zero;
                }
                break;
            }
            case 2: {
                register void *transition_parent __asm__("r4");
                SetActorAction(state->record,60);
                /* Stack argument evaluation defines the parent copy at its
                 * real outgoing store, after earlier stack words. */
                state->transition=CreateTransition(state->record,&state->ready,1,2,0,60,0,({ transition_parent=task; __asm__("" : "+r"(transition_parent)); transition_parent; }));
                state->variant=1;
                break;
            }
            }
        } else {
            u32 action=0;
            register u32 skip_transition __asm__("r8");
            __asm__("" : "+r"(action));
            skip_transition=action;
            __asm__("" : "+r"(skip_transition));
            switch(state->subtype) {
            case 0:
                action=88;
                state->y-=20;
                state->variant=1;
                break;
            case 4: {
                register u32 byte_offset __asm__("r0");
                u16 *offset;
                u32 frame_base;
                {
                    register struct Offset4 *to __asm__("r1")=&work.small.offsets;
                    register const struct Offset4 *from __asm__("r0")=&data_08149C44;
                    /* Exact original16B snapshot; all memory effects declared. */
                    __asm__ volatile("ldmia %0!, {r2, r6, r7}\n\t"
                            "stmia %1!, {r2, r6, r7}\n\t"
                            "ldr %0, [%0]\n\tstr %0, [%1]"
                        : "+l"(from), "+l"(to)
                        : : "r2", "r6", "r7", "memory");
                }
                action=84;
                byte_offset=(s8)direction*4;
                __asm__("" : "+r"(byte_offset));
                /* Original forms the row from the numeric frame base, then
                 * applies the signed byte offset and the small-object bias. */
                frame_base=(u32)&work.small.offsets-16;
                __asm__("" : "+r"(frame_base));
                frame_base+=byte_offset;
                frame_base+=16;
                offset=(u16*)frame_base;
                {
                    register u32 offset_x __asm__("r0")=offset[0];
                    register u32 origin_x __asm__("r4")=(u16)state->x;
                    /* Direction has been consumed. These two observed values
                     * coexist only until the following halfword store. */
                    __asm__("" : "+r"(offset_x), "+r"(origin_x));
                    state->x=offset_x+origin_x;
                }
                {
                    register u32 offset_y __asm__("r0")=offset[1];
                    register u32 origin_y __asm__("r6")=(u16)state->y;
                    __asm__("" : "+r"(offset_y), "+r"(origin_y));
                    state->y=offset_y+origin_y;
                }
                state->variant=2;
                break;
            }
            case 5:
            case 6: {
                register u32 large_pointer __asm__("r7")=(u32)&work.large;
                register u32 large_base __asm__("ip");
                register u32 group __asm__("r1");
                register u32 byte_offset __asm__("r0");
                u16 *offset;
                __asm__("mov %0, %1" : "=r"(large_base) : "r"(large_pointer));
                {
                    register void *to __asm__("r0")=(void*)large_base;
                    register const struct Offset8 *from __asm__("r1")=&data_08149C54;
                    /* Original32B snapshot, including its changing word groups. */
                    __asm__ volatile("ldmia %0!, {r2, r3, r6}\n\t"
                            "stmia %1!, {r2, r3, r6}\n\t"
                            "ldmia %0!, {r2, r3, r7}\n\t"
                            "stmia %1!, {r2, r3, r7}\n\t"
                            "ldmia %0!, {r6, r7}\n\tstmia %1!, {r6, r7}"
                        : "+l"(from), "+l"(to)
                        : : "r2", "r3", "r6", "r7", "memory");
                }
                group=0;
                __asm__("" : "+r"(group));
                action=84;
                if(state->subtype==6) {group=1;action=88;}
                byte_offset=(s8)direction*4;
                __asm__("" : "+r"(byte_offset));
                group<<=4;
                __asm__("" : "+r"(group));
                byte_offset+=group;
                offset=(u16*)(byte_offset+large_base);
                {
                    register u32 offset_x __asm__("r1")=offset[0];
                    register u32 origin_x __asm__("r2")=(u16)state->x;
                    __asm__("" : "+r"(offset_x), "+r"(origin_x));
                    state->x=offset_x+origin_x;
                }
                {
                    register u32 offset_y __asm__("r0")=offset[1];
                    register u32 origin_y __asm__("r4")=(u16)state->y;
                    __asm__("" : "+r"(offset_y), "+r"(origin_y));
                    state->y=offset_y+origin_y;
                }
                state->variant=0;
                break;
            }
            case 7: {
                register u32 byte_offset __asm__("r0");
                u16 *offset;
                u32 frame_base;
                work.small.offsets=data_08149C74;
                {
                    register u32 flag_source __asm__("r6")=1;
                    __asm__("" : "+r"(flag_source));
                    skip_transition=flag_source;
                }
                byte_offset=(s8)direction*4;
                __asm__("" : "+r"(byte_offset));
                /* Original forms the row from the numeric frame base, then
                 * applies the signed byte offset and the small-object bias. */
                frame_base=(u32)&work.small.offsets-16;
                __asm__("" : "+r"(frame_base));
                frame_base+=byte_offset;
                frame_base+=16;
                offset=(u16*)frame_base;
                {
                    register u32 offset_value __asm__("r0")=offset[0];
                    register u32 origin_value __asm__("r7")=(u16)state->x;
                    __asm__("" : "+r"(offset_value), "+r"(origin_value));
                    state->x=offset_value+origin_value;
                }
                {
                    register u32 offset_value __asm__("r0")=offset[1];
                    register u32 origin_value __asm__("r1")=(u16)state->y;
                    __asm__("" : "+r"(offset_value), "+r"(origin_value));
                    state->y=offset_value+origin_value;
                }
                state->variant=4;
                state->delay=10;
                break;
            }
            case 14:
                action=84;
                state->y-=24;
                state->variant=3;
                break;
            }
            {
                register u32 transition_decision __asm__("r2")=skip_transition;
                /* The low comparison copy dies before either helper call;
                 * the original R8 decision still feeds the later zero words. */
                __asm__("" : "+r"(transition_decision));
            if(!transition_decision) {
                SetActorAction(state->record,action);
                {
                    register void *transition_record __asm__("r0")=state->record;
                    register u8 *ready_out __asm__("r1")=&state->ready;
                    register u32 transition_zero __asm__("r3")=skip_transition;
                    register void *transition_parent __asm__("r4");
                    /* These three real inputs coexist before the two outgoing
                     * zero stores; R3 is then free for the fourth argument 2. */
                    __asm__("" : "+r"(transition_record), "+r"(ready_out), "+r"(transition_zero));
                    state->transition=CreateTransition(transition_record,ready_out,1,2,transition_zero,60,transition_zero,({ transition_parent=task; __asm__("" : "+r"(transition_parent)); transition_parent; }));
                }
            } else {
                RestoreActorAction(state->record);
            }
            }
        }
        {
            register struct StageEvent *phase_event __asm__("r6")=event;
            __asm__("" : "+r"(phase_event));
            phase_event->state++;
        }
        break;
    }
    case 257: {
        register void *actor_pending __asm__("r2");
        register void *overlay_parent __asm__("r6");
        u32 delay=state->delay;
        if(delay) {
            delay--;
            state->delay=delay;
            if((u16)delay) break;
        }
        actor_pending=PollActorChild(state->actor_child);
        __asm__("" : "+r"(actor_pending));
        state->actor_child=actor_pending;
        if(actor_pending) break;
        if(state->transition && !state->ready) break;
        ConfigureEffectBackground(data_088F58E0,0,2,
            ({ register int x __asm__("r3"); register u32 offset __asm__("r7");
               __asm__("mov %1, #6\n\tldrsh %0, [%2, %1]" : "=&l"(x), "=&l"(offset) : "l"(state)); x; }),
            ({ register int y __asm__("r1"); register u32 offset __asm__("r4");
               __asm__("mov %1, #8\n\tldrsh %0, [%2, %1]" : "=&l"(y), "=&l"(offset) : "l"(state)); y; }),
            (u32)actor_pending);
        state->sequence=CreateSequenceTask(data_0894D69C,task);
        /* Each real table has its own ROM identity. Variant is observed
         * again after each callback; no descriptor pointer is cached. */
        state->first=CreateSecondaryTask(gStageFourFirstDescriptors[state->variant],task);
        state->second=CreateSecondaryTask(gStageFourSecondDescriptors[state->variant],task);
        state->overlay=CreateOverlayTask((const void*)(data_08395ADC+(u32)state->type*8),1,4,0,({ __asm__("mov %0, %1" : "=r"(overlay_parent) : "r"(task)); overlay_parent; }));
        {
            register struct StageEvent *phase_event __asm__("r7");
            register u32 phase_value __asm__("r0");
            /* Actual original halfword increment and its defined pointer. */
            __asm__ volatile("mov %0, %2\n\tldrh %1, [%0]\n\t"
                    "add %1, #1\n\tstrh %1, [%0]"
                : "=&r"(phase_event), "=&l"(phase_value) : "r"(event)
                : "memory", "cc");
        }
        break;
    }
    case 258:
        if(!(u8)PollStageHandleArray(&state->first,2)) break;
        state->sequence=PollSequenceTask(state->sequence);
        if(state->sequence) break;
        {
            u32 mask=GetDisplayShadowHighBitMask(2);
            data_03000940 &= ~mask;
        }
        {
            u32 clear_zero=(u32)PollActorChild(state->transition);
            u8 *destination;
            register u16 *clear_second __asm__("r0");
            register struct StageEvent *phase_event __asm__("r2");
            register u32 done __asm__("r0");
            state->transition=(void*)clear_zero;
            if(clear_zero) break;
            work.small.clear.first=clear_zero;
            destination=data_03003920;
            {
                register u8 *fill_destination __asm__("r1")=destination;
                /* The persistent destination and the actual call argument
                 * coexist before the copy-control word is loaded. */
                __asm__("" : "+r"(destination), "+r"(fill_destination));
                CpuSet(&work.small.clear.first,fill_destination,0x01000040);
            }
            /* The second source is the defined halfword at SP+18. The
             * following ordinary store and call both consume that address. */
            clear_second=&work.small.clear.second;
            *clear_second=clear_zero;
            {
                register u32 destination_step __asm__("r1")=512;
                /* R1 holds the actual byte stride only until the update, then
                 * receives the new destination as the second call argument. */
                __asm__("" : "+r"(destination_step));
                destination+=destination_step;
                {
                    register u8 *fill_destination __asm__("r1")=destination;
                    __asm__("" : "+r"(destination), "+r"(fill_destination));
                    CpuSet(clear_second,fill_destination,0x01000070);
                }
            }
            work.small.clear.word=clear_zero;
            CpuFastSet(&work.small.clear.word,(void*)0x0600ffc0,0x01000010);
            /* Both terminal store inputs are already fully defined. Their
             * real values need no opaque read/write redefinition here. */
            done=2;
            phase_event=event;
            phase_event->state=done;
        }
        break;
    }
    return 0;
}
