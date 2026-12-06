typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
/* Architectural SP is a live input; no C frame pointer is requested. */
register u8 *scene_current_sp __asm__("sp");
struct SceneContext {u16 state;u8 unknown02[2];const u32 *ids;u32 count;u8 unknown12[8];u8 definition;};
struct SceneRamp {u16 value;u8 unknown02[10];};
struct SceneEvent {u32 unknown00;void *record;u8 unknown08[12];u16 parameter20,parameter22,parameter24;u8 unknown26[2];};
struct MultiActorScene {
    u8 variant,unknown01;u16 counter;u8 delay,threshold,next,unknown07;
    u32 unknown08;void *primary,*stage;u8 count,unknown21[3];
    const u32 *ids;void *actors[12];u8 planes[12];void *tasks[2];
    void *prelude,*window;struct SceneRamp ramp;void *overlay;
};
struct SceneDisplay {u16 control;u8 unknown02[64];volatile u8 byte66;u8 unknown67;volatile u8 byte68;u8 unknown69[5];volatile u8 byte74,byte75,byte76,byte77;};
extern struct SceneDisplay gSceneDisplay;
extern const u8 gSceneResource[],gSceneOverlay[],gActorDelays[];
extern void SceneStageCallback(void) asm("SceneStageCallbackSymbol");
extern void SceneActorCallback(void) asm("SceneActorCallbackSymbol");
extern void *ResolveSceneRecord(u32) asm("RetailCall_080DD34C");
extern void SetActorSequence(void*,u32) asm("RetailCall_080DE10C");
extern void SetSceneResource(const void*,u32,u32,u32,u32) asm("RetailCall_080D45D0");
extern void ResumeScene(void) asm("RetailCall_080D35D8");
extern void *CreateSceneTask(void(*)(void),u32,const struct SceneEvent*,void*) asm("RetailCall_08005B6C");
extern void *PollSceneTask(void*) asm("RetailCall_080E051C");
extern void *StartScenePrelude(u8,void*) asm("RetailCall_0811ECD0");
extern void *PollScenePrelude(void*) asm("RetailCall_0811ED14");
extern void *CreateSceneWindow(void*) asm("RetailCall_0811EC30");
extern u32 WindowMask(u32) asm("RetailCall_080035F8");
extern void ChangeRecordFlag(void*,u8) asm("RetailCall_080DBEB4");
extern void SetActorWindowState(void*,u32,u32) asm("RetailCall_080DD7B0");
extern void CollectActorPlanes(void**,u8*,u8) asm("RetailCall_0811CC9C");
extern void InitializeRamp(struct SceneRamp*,s32,s32,s32) asm("RetailCall_080E0608");
extern void *StartSceneOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080DFD8C");
extern void AdvanceRamp(struct SceneRamp*) asm("RetailCall_080E064C");
extern void ApplySceneWindow(void*,u32,u32,u16) asm("RetailCall_080DAC40");
extern u8 RampDone(struct SceneRamp*) asm("RetailCall_080E0690");
extern void ReadSceneWindowLayers(u8*,u8*) asm("RetailCall_0801E610");
extern u32 LayerWindowMask(u32) asm("RetailCall_080035D0");
extern void PrepareSceneWindowEnd(void*) asm("RetailCall_080DADFC");
extern void CopySceneBytes(void*,const void*,u32) asm("RetailCall_081443FC");
extern u8 PollSceneTasks(void**,u32) asm("RetailCall_080E0570");
extern void PrepareSceneActor(void*) asm("RetailCall_080DE390");
extern u32 SceneLayerMask(u32) asm("RetailCall_080035A8");
extern void *DeleteSceneWindow(void*) asm("RetailCall_080D9B64");
typedef char WorkSize[(sizeof(struct MultiActorScene)==120)?1:-1];
typedef char EventSize[(sizeof(struct SceneEvent)==28)?1:-1];
typedef char RampSize[(sizeof(struct SceneRamp)==12)?1:-1];
u32 AdvanceMultiActorScene(void*,struct SceneContext*,struct MultiActorScene*) asm("OriginalSceneDefinitionQuestion_0011CDCC");
u32 AdvanceMultiActorScene(void *owner,struct SceneContext *context,struct MultiActorScene *work)
{
    register void *entry_owner __asm__("r0") = owner;
    register u32 entry_state __asm__("r1") = (u32)context;
    register struct MultiActorScene *entry_work __asm__("r2") = work;
    register void *owner_live __asm__("r9");
    register struct SceneContext *context_live __asm__("r10");
    struct MultiActorScene *actual_work;
    s32 state;
    struct SceneRamp *phase_ramp;
    register struct SceneContext *write_context __asm__("r2");
    register u32 write_value __asm__("r0");
    __asm__ volatile("mov %0, %4\n\tmov %1, %3\n\tadd %2, %5, #0\n\tldrh %3, [%3]"
        : "=&h"(owner_live), "=&h"(context_live), "=&l"(actual_work), "+l"(entry_state)
        : "l"(entry_owner), "l"(entry_work) : "cc", "memory");
    state=entry_state;
    switch(state) {
    case 0: {
        const u32 *ids=context_live->ids;
        u32 count;
        u16 index;
        register u32 loop_count __asm__("r2");
        actual_work->variant=context_live->definition+126;
        actual_work->primary=ResolveSceneRecord(*ids++);
        actual_work->ids=ids;
        { register struct SceneContext *count_context __asm__("r1")=context_live;
          __asm__("" : "+l"(count_context));
          count=count_context->count-1; }
        actual_work->count=count;
        index=0;
        if(index<count) do {
            void *actor=ResolveSceneRecord(actual_work->ids[index]);
            actual_work->actors[index]=actor;
            SetActorSequence(actor,12);
            index++;
            loop_count=actual_work->count;
            __asm__("" : "+l"(loop_count));
        } while(index<loop_count);
        SetSceneResource(gSceneResource,6,0,0,1);
        break;
    }
    case 1:
        ResumeScene();
        break;
    case 256: {
        struct SceneEvent stage_event;
        stage_event.parameter20=0x159;
        stage_event.parameter22=0x402;
        stage_event.parameter24=386+actual_work->variant;
        stage_event.record=actual_work->primary;
        actual_work->stage=CreateSceneTask(SceneStageCallback,40,&stage_event,owner_live);
        goto advance_state;
    }
    case 257:
        actual_work->stage=PollSceneTask(actual_work->stage);
        if(actual_work->stage) break;
        actual_work->prelude=StartScenePrelude(1,owner_live);
        __asm__ volatile("mov %0, %2\n\tldrh %1, [%0]\n\tadd %1, #1"
            : "=&l"(write_context), "=&l"(write_value) : "h"(context_live) : "cc", "memory");
        goto store_individual_state;
    case 258: {
        void *completed=PollScenePrelude(actual_work->prelude);
        u32 mask;
        u8 index;
        register void **actors __asm__("r6");
        register u8 *planes __asm__("r8");
        actual_work->prelude=completed;
        if(completed) break;
        actual_work->window=CreateSceneWindow(owner_live);
        {
            u32 value=gSceneDisplay.byte66&0xDF;

            gSceneDisplay.byte66=value;
        }

        gSceneDisplay.byte74=(u32)completed;
        mask=WindowMask(2);
        mask|=WindowMask(3);

        gSceneDisplay.byte75=63&~mask;

        gSceneDisplay.byte76=(u32)completed;

        gSceneDisplay.byte77=16;
        index=0;
        actors=actual_work->actors;
        planes=actual_work->planes;
        __asm__("" : "+h"(planes));
        phase_ramp=&actual_work->ramp;
        for(;index<actual_work->count;index++) {
            register u32 actor_slot __asm__("r4")=(u32)index<<2;
            __asm__ volatile("add %0, %1, %0" : "+l"(actor_slot) : "l"(actors) : "cc");
            ChangeRecordFlag(*(void **)actor_slot,1);
            SetActorWindowState(*(void **)actor_slot,1,1);
        }
        CollectActorPlanes(actors,planes,actual_work->count);
        InitializeRamp(phase_ramp,0,159,90);
        actual_work->overlay=StartSceneOverlay(gSceneOverlay,1,4,0,owner_live);
        write_context=context_live;
        write_value=write_context->state+1;
        goto store_individual_state;
    }
    case 259: {
        u8 layer_a;
        /* Fixed-profile frame ABI: the second independent byte OUT occupies
         * live byte 33 of the original 76-byte frame. No C padding or extra
         * stack object is introduced. Revalidate the entire method if its
         * frame changes; this is explicit mixed ABI glue, not portable C. */
        enum { SCENE_SECOND_LAYER_OUT_SP = 33 };
        register u8 *out_a __asm__("r8");
        register u8 *out_b __asm__("r9");
        register u8 *call_a __asm__("r0");
        u8 *call_b;
        register u32 mask __asm__("r4");
        register struct SceneDisplay *display __asm__("r6");
        u32 base;
        u8 index,done;
        { register struct SceneRamp *active_ramp __asm__("r4")=&actual_work->ramp;
          __asm__("" : "+l"(active_ramp));
          AdvanceRamp(active_ramp);
          ApplySceneWindow(actual_work->window,120,56,active_ramp->value);
          done=RampDone(active_ramp);
          phase_ramp=active_ramp; }
        if(!done) break;
        call_a=&layer_a;out_a=call_a;
        __asm__ volatile ("mov %0, %1\n\tadd %0, %2"
                          : "=l"(call_b)
                          : "I"(SCENE_SECOND_LAYER_OUT_SP), "k"(scene_current_sp)
                          : "cc");
        out_b=call_b;
        __asm__("" : "+l"(call_a), "+l"(call_b), "+h"(out_a), "+h"(out_b));
        ReadSceneWindowLayers(call_a,call_b);
        mask=LayerWindowMask(2);
        __asm__("" : "+l"(mask));
        { register u32 second_mask __asm__("r0")=LayerWindowMask(3);
          display=&gSceneDisplay;
          __asm__("" : "+l"(mask), "+l"(second_mask), "+l"(display));
          mask|=second_mask; }
        mask|=32;
        base=63;
        __asm__("" : "+l"(base));

        { register u32 first_value __asm__("r0")=base&~mask;
          register volatile u8 *first_byte __asm__("r2")=&display->byte66;
          __asm__("" : "+l"(first_value), "+l"(first_byte));
          (void)*first_byte;
          *first_byte=first_value; }
        { register u8 *read_a __asm__("r2")=out_a;
          register u32 argument_a __asm__("r0")=*read_a;
          __asm__("" : "+l"(read_a), "+l"(argument_a));
          mask=LayerWindowMask(argument_a); }
        { register u8 *read_b __asm__("r1")=out_b;
          register u32 argument_b __asm__("r0")=*read_b;
          __asm__("" : "+l"(read_b), "+l"(argument_b));
          mask|=LayerWindowMask(argument_b); }
        base&=~mask;

        display->byte68=base;
        PrepareSceneWindowEnd(actual_work->window);
        for(index=0;index<actual_work->count;index++)
            SetActorWindowState(actual_work->actors[index],0,1);
        InitializeRamp(phase_ramp,0,159,40);
        actual_work->delay=50;
        goto advance_state;
    }
    case 260: {
        u8 delays[8];
        struct SceneEvent actor_event;
        struct SceneRamp *ramp;
        void **tasks;
        register u8 *copy_destination __asm__("r2");
        register u8 *saved_delays __asm__("r8");
        copy_destination=delays;
        saved_delays=copy_destination;
        __asm__("" : "+l"(copy_destination), "+h"(saved_delays));
        CopySceneBytes(saved_delays,gActorDelays,8);
        if(actual_work->delay) {
            actual_work->delay--;
            if(actual_work->delay) break;
        }
        tasks=actual_work->tasks;
        PollSceneTasks(tasks,2);
        { register u32 next_index __asm__("r0")=actual_work->next;
          register u32 actor_count __asm__("r1")=actual_work->count;
          __asm__("" : "+l"(next_index), "+l"(actor_count));
          if(next_index<actor_count) {
            register u32 counter __asm__("r0")=actual_work->counter;
            register u32 threshold __asm__("r2")=actual_work->threshold;
            __asm__("" : "+l"(counter), "+l"(threshold));
            if(counter==threshold) {
            u32 slot;
            register void **actors __asm__("r5");
            register u32 reloaded_next __asm__("r0");
            reloaded_next=*(volatile u8 *)&actual_work->next;
            reloaded_next<<=2;
            __asm__("" : "+l"(reloaded_next));
            actors=actual_work->actors;
            __asm__ volatile("add %0, %1, %0" : "+l"(reloaded_next) : "l"(actors) : "cc");
            PrepareSceneActor(*(void **)reloaded_next);
            slot=((0u-(u32)actual_work->tasks[0])|(u32)actual_work->tasks[0])>>31;
            actor_event.parameter20=actual_work->planes[actual_work->next];
            actor_event.parameter22=slot+10;
            { register u32 record_offset __asm__("r0")=(u32)actual_work->next<<2;
              __asm__ volatile("add %0, %0, %1" : "+l"(actors) : "l"(record_offset) : "cc");
              actor_event.record=*actors; }
            { void *created=CreateSceneTask(SceneActorCallback,12,&actor_event,owner_live);
              register u32 task_slot __asm__("r4")=slot<<2;
              register void **task_base __asm__("r6")=tasks;
              __asm__ volatile("add %0, %1, %0" : "+l"(task_slot) : "l"(task_base) : "cc");
              *(void **)task_slot=created; }
            actual_work->threshold+=saved_delays[actual_work->next];
            actual_work->next++;
            }
          }
        }
        ramp=&actual_work->ramp;
        AdvanceRamp(ramp);
        actual_work->counter++;
        ApplySceneWindow(actual_work->window,120,56,ramp->value);
        if(!RampDone(ramp) || actual_work->next<actual_work->count) break;
        {
            u32 mask=SceneLayerMask(2);
            u32 control=gSceneDisplay.control;
            control&=~mask;
            gSceneDisplay.control=control;
        }
        {
            u32 mask=SceneLayerMask(3);
            u32 control=gSceneDisplay.control;
            control&=~mask;
            control&=0xDFFF;
            gSceneDisplay.control=control;
        }
advance_state: {
        register struct SceneContext *common_context __asm__("r1")=context_live;
        register u32 common_value __asm__("r0")=common_context->state+1;
        __asm__("" : "+l"(common_context), "+l"(common_value));
        common_context->state=common_value;
        break;
    }
    }
    case 261:
        actual_work->window=DeleteSceneWindow(actual_work->window);
        if(actual_work->window) break;
        if(!PollSceneTasks(actual_work->tasks,2)) break;
        write_value=2;
        write_context=context_live;
store_individual_state:
        __asm__("" : "+l"(write_context), "+l"(write_value));
        write_context->state=write_value;
        break;
    }
    return 0;
}
