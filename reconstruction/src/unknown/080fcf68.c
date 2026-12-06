extern const unsigned char data_0894AAB0[], data_0894DA50[];
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct TaskNode TaskNode;
struct ScanlineEvent { u16 phase,unknown02; void *record; u8 unknown08[12]; u16 definition,variant; u8 unknown18[4]; };
struct ScanlineRamp { u16 value; s16 remaining,error; u16 step,period,magnitude; };
struct ScanlineWork {
    u16 timer;
    u8 variant,kind,ready,unknown05[3];
    s16 x,y;
    TaskNode *continuation;
    u32 unknown16;
    void *actor,*target;
    u8 positioned_output[12];
    TaskNode *positioned,*sequence,*palette;
    u32 scanline_handle;
    void *record;
    TaskNode *initial,*transfer,*secondary;
    u32 unknown72;
    TaskNode *stage;
    struct ScanlineRamp ramp;
};
typedef char ScanlineWorkSize[sizeof(struct ScanlineWork)==92?1:-1];
typedef char ScanlineEventSize[sizeof(struct ScanlineEvent)==28?1:-1];
extern const u8 ScanlineInitialResource[],ScanlinePositionedResource[],ScanlineSecondaryRows[];
extern const u8 ScanlineStageActor[],ScanlineStageRamp[],ScanlineStagePositioned[];
extern const u8 ScanlineBreaks[],ScanlinePolarities[];
extern TaskNode *CreateScanlineInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupScanlineInputs(void);
extern TaskNode *PollScanlineInitial(TaskNode *);
extern TaskNode *CreateScanlineContinuation(void *,u8,u8,u32,TaskNode *);
extern TaskNode *CreateScanlinePalette(const void *,TaskNode *);
extern void *GetScanlineTarget(void *,u8);
extern u32 TestScanlineTargetFlag7(void *);
extern void *ProjectScanlineTarget(void *,s16 *,s16 *,u8);
extern TaskNode *CreateScanlineSecondary(void *,const void *,u32,u32,u32,TaskNode *,u32);
extern void *GetScanlineTargetActor(void *);
extern u32 ReadScanlineRecordProperty(void *,u8);
extern void SetScanlineActorMode(void *,u32);
extern void ProjectScanlineActor(void *,s16 *,s16 *);
extern u32 ReadScanlineActorState(void *);
extern void SetScanlineActorOption(void *,u8);
extern TaskNode *CreateScanlineTransfer(void *,void *,void *,u32,TaskNode *);
extern TaskNode *PollScanlineTransfer(TaskNode *);
extern u32 CreateScanlineHandle(u8,u32,TaskNode *);
extern TaskNode *CreateScanlineSequence(const void *,TaskNode *);
extern void InitializeScanlineRamp(struct ScanlineRamp *,u16,u16,u16);
extern u32 IsScanlineRampComplete(const struct ScanlineRamp *);
extern void *CopyScanlineBytes(void *,const void *,u32);
extern void AdvanceScanlineRamp(struct ScanlineRamp *);
extern u16 *GetScanlineBuffer(u32);
extern void PublishScanlineBuffer(u32);
extern TaskNode *PollScanlineSequence(TaskNode *);
extern u32 PollScanlineHandle(u32);
extern void *GetScanlineActorUnit(void *);
extern u32 ReadScanlineUnitEDBit5(void *);
extern void TriggerScanlineActor(void *,u32);
extern void StopScanlineActor(void *);
extern u32 IsScanlineActorFinished(void *);
extern void SetScanlineActorAlternation(void *,u8);
extern TaskNode *CreateScanlinePositioned(int,int,int,u8,u32,void *,const void *,TaskNode *);
extern TaskNode *CreateScanlineStage(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *PollScanlinePalette(TaskNode *);
extern TaskNode *PollScanlineContinuation(TaskNode *);
extern TaskNode *PollScanlinePositioned(TaskNode *);
extern TaskNode *PollScanlineSecondary(TaskNode *);

u32 OriginalActionCallback_000FCF68(TaskNode *,struct ScanlineEvent *,struct ScanlineWork *);
u32 OriginalActionCallback_000FCF68(TaskNode *incoming_task,struct ScanlineEvent *incoming_event,struct ScanlineWork *incoming_work)
{
    register TaskNode *task __asm__("r6");
    register struct ScanlineEvent *event __asm__("r8");
    register struct ScanlineWork *work __asm__("r5");
    register TaskNode *task_input __asm__("r0") = incoming_task;
    register struct ScanlineEvent *event_input __asm__("r1") = incoming_event;
    register struct ScanlineWork *work_input __asm__("r2") = incoming_work;
    const void *stage_resource;
    register u32 next_phase __asm__("r0");
    register u16 *phase_target __asm__("r2");
    /* Original CF72..CF76: three actual entry pointer captures, no stack code. */
    __asm__("add %0, %3, #0\n\tmov %1, %4\n\tadd %2, %5, #0"
            : "=r"(task), "=r"(event), "=r"(work)
            : "r"(task_input), "r"(event_input), "r"(work_input) : "cc");
    /* The original first phase read still consumes the incoming R1 pointer. */
    switch(event_input->phase) {
    case 0: {
        u8 count;
        register struct ScanlineEvent *source_event __asm__("r1") = event;
        register u32 variant_snapshot __asm__("r0");
        register void *record_snapshot __asm__("r4");
        /* Original source base is consumed by the two actual field reads. */
        __asm__("" : : "r"(source_event));
        variant_snapshot=source_event->variant;
        work->variant=variant_snapshot;
        record_snapshot=source_event->record;
        /* Both actual snapshots feed the following store/count/helper. */
        __asm__("" : : "r"(variant_snapshot), "r"(record_snapshot));
        work->record=record_snapshot;
        count=2;
        if((u8)variant_snapshot!=0) count=0;
        work->initial=CreateScanlineInitial(record_snapshot,ScanlineInitialResource,count,0,0,task);
        break;
    }
    case 1:
        CleanupScanlineInputs();
        break;
    case 256:
        work->initial=PollScanlineInitial(work->initial);
        if(work->initial!=0) break;
        work->continuation=CreateScanlineContinuation(work->record,1,0,(u32)&work->ready,task);
        if(work->continuation==0) goto set_phase_two;
        goto advance_event;
    case 257: {
        register u32 ready_snapshot __asm__("r0") = work->ready;
        /* One original byte read feeds both actual conditions. */
        __asm__("" : : "r"(ready_snapshot));
        if(ready_snapshot==0) break;
        if(ready_snapshot==2) {
            next_phase=264;
            goto set_phase;
        }
        work->palette=CreateScanlinePalette(data_0894AAB0,task);
        work->target=GetScanlineTarget(work->record,0);
        if((u8)TestScanlineTargetFlag7(work->target)==0) {
            work->actor=ProjectScanlineTarget(work->target,&work->x,&work->y,0);
            work->secondary=CreateScanlineSecondary(work->target,0,12,0,4,task,20);
            /* Original FD0A4: exactly one real halfword write; prevent tail folding. */
            { register u32 phase_value __asm__("r0") = 264; register u16 *phase_target __asm__("r1") = &event->phase; __asm__("strh %1, %0" : "=m"(*phase_target) : "r"(phase_value)); }
            break;
        }
        /* FD0AE..FD0B4: real timer store, target capture, phase read and add. */
        next_phase=8;
        __asm__("strh %0, %1\n\tmov %2, %3\n\tldrh %0, [%2]\n\tadd %0, #1"
                : "+r"(next_phase), "=m"(work->timer), "=r"(phase_target)
                : "r"(event) : "cc", "memory");
        goto store_phase;
    }
    case 258: {
        u32 raw_timer;
        raw_timer=(u32)work->timer-1;
        work->timer=raw_timer;
        if((u16)raw_timer!=0) break;
        work->actor=GetScanlineTargetActor(work->target);
        work->kind=1;
        if((u8)ReadScanlineRecordProperty(work->target,0)!=0) work->kind=0;
        SetScanlineActorMode(work->actor,8);
        ProjectScanlineActor(work->actor,&work->x,&work->y);
        stage_resource=ScanlineStageActor;
        goto create_stage;
    }
    case 259:
        if((s8)ReadScanlineActorState(work->actor)!=2) break;
        SetScanlineActorOption(work->actor,1);
        work->transfer=CreateScanlineTransfer(work->actor,(void *)0x0600F9E0,(void *)0x06005000,0,task);
        {
            register u32 incremented_phase __asm__("r0");
            register u16 *phase_address __asm__("r2") = &event->phase;
            /* FD12E/FD130: one actual halfword read then full-word increment. */
            __asm__("ldrh %0, %1\n\tadd %0, #1" : "=r"(incremented_phase) : "m"(*phase_address) : "cc");
            next_phase=incremented_phase;
            phase_target=phase_address;
        }
        goto store_phase;
    case 260:
        work->transfer=PollScanlineTransfer(work->transfer);
        if(work->transfer!=0) break;
        work->scanline_handle=CreateScanlineHandle(3,0,task);
        work->sequence=CreateScanlineSequence(data_0894DA50,task);
        InitializeScanlineRamp(&work->ramp,0,8,30);
        stage_resource=ScanlineStageRamp;
        goto create_stage;
    case 261: {
        register struct ScanlineRamp *ramp __asm__("r6") = &work->ramp;
        /* Original real ramp producer; task is dead on this phase path. */
        __asm__("" : : "r"(ramp));
        /* This phase first forms the ramp before polling it. */
        
        if((u8)IsScanlineRampComplete(ramp)==0) {
            u8 breaks[3],polarities[3];
            u16 *buffer;
            u8 cursor,row;
            u32 raw_x,raw_y;
            s16 base_x,base_y;
            CopyScanlineBytes(breaks,ScanlineBreaks,3);
            CopyScanlineBytes(polarities,ScanlinePolarities,3);
            AdvanceScanlineRamp(ramp);
            buffer=GetScanlineBuffer(work->scanline_handle);
            raw_x=16u-(u32)(u16)work->x;
            raw_y=(u32)(u16)work->y-56u;
            cursor=0;
            row=0;
            base_y=(s16)raw_y;
            base_x=(s16)raw_x;
            
            do {
                if(row==*(u8 *)((u32)breaks+(u32)cursor)) cursor++;
                {
                    register u16 *scanline_destination __asm__("r1");
                    register int scanline_value __asm__("r0");
                    if(*(u8 *)((u32)polarities+(u32)cursor)!=0) {
                        scanline_destination=(u16 *)((u32)buffer+((u32)(base_y+row)<<1));
                        scanline_value=base_x-ramp->value;
                    } else {
                        scanline_destination=(u16 *)((u32)buffer+((u32)(base_y+row)<<1));
                        scanline_value=base_x+ramp->value;
                    }
                    /* FD202: exactly one real halfword write of the word result. */
                    __asm__("strh %1, %0" : "=m"(*scanline_destination) : "r"(scanline_value));
                }
                row++;
            } while(row<=64);
            PublishScanlineBuffer(work->scanline_handle);
        }
        work->sequence=PollScanlineSequence(work->sequence);
        if(work->sequence!=0) break;
        work->scanline_handle=PollScanlineHandle(work->scanline_handle);
        if(work->scanline_handle!=0) break;
        if(work->kind==0) {
            if((u8)ReadScanlineUnitEDBit5(GetScanlineActorUnit(work->actor))==0)
                SetScanlineActorMode(work->actor,20);
            else
                SetScanlineActorMode(work->actor,12);
            TriggerScanlineActor(work->actor,2);
        } else {
            StopScanlineActor(work->actor);
        }
        work->timer=6;
        phase_target=&event->phase;
        next_phase=(u32)*phase_target+1;
        goto store_phase;
    }
    case 262: {
        u32 raw_timer;
        if((u8)IsScanlineActorFinished(work->actor)==0) break;
        raw_timer=(u32)work->timer-1;
        work->timer=raw_timer;
        SetScanlineActorAlternation(work->actor,raw_timer&1);
        if(work->timer!=0) goto callback_exit;
        goto advance_event;
    }
    case 263:
        SetScanlineActorAlternation(work->actor,1);
        work->secondary=CreateScanlineSecondary(work->target,
            (const void *)((u32)ScanlineSecondaryRows+(u32)work->kind*20),12,0,4,task,0);
        if(work->kind==1) {
            work->positioned=CreateScanlinePositioned(work->x,work->y,0,1,3,work->positioned_output,
                                                    ScanlinePositionedResource,task);
            stage_resource=ScanlineStagePositioned;
            goto create_stage;
        }
        goto advance_event;
create_stage:
        work->stage=CreateScanlineStage(stage_resource,1,4,0,task);
advance_event:
        {
            register u16 *advance_address __asm__("r1") = &event->phase;
            register u32 advanced_phase __asm__("r0");
            __asm__("" : : "r"(advance_address));
            advanced_phase=(u32)*advance_address+1;
            /* FD300: separate actual advance store, not the final set store. */
            __asm__("strh %1, %0" : "=m"(*advance_address) : "r"(advanced_phase));
        }
        break;
    case 264:
        work->palette=PollScanlinePalette(work->palette);
        if(work->palette!=0) break;
        work->continuation=PollScanlineContinuation(work->continuation);
        if(work->continuation!=0) break;
        work->positioned=PollScanlinePositioned(work->positioned);
        if(work->positioned!=0) break;
        work->secondary=PollScanlineSecondary(work->secondary);
        if(work->secondary!=0) break;
set_phase_two:
        next_phase=2;
set_phase:
        phase_target=&event->phase;
store_phase:
        /* All incoming paths define the actual R0 word and R2 address. */
        __asm__("strh %1, %0" : "=m"(*phase_target) : "r"(next_phase));
        break;
    }
callback_exit:
    return 0;
}

/* Original FD356..FD358 are owned zero alignment after the sole return.
 * Keep the original complete function envelope; no code or prefix is trimmed. */
__asm__(".balign 4, 0\n.size OriginalActionCallback_000FCF68, .-OriginalActionCallback_000FCF68");
