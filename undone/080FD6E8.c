typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct TaskNode TaskNode;
struct BandEvent {u16 phase,unknown02; void *record; u8 unknown08[12]; u16 definition,variant; u8 unknown18[4];};
struct BandRamp {u16 value; s16 remaining,error; u16 step,period,magnitude;};
struct BandWork {
    u16 timer;
    u8 variant,ready,unknown04[2];
    s16 x,y;
    u8 rows[320];
    u8 unknown330[2];
    TaskNode *continuation;
    u32 unknown336;
    void *projected,*target;
    TaskNode *sequence,*palette,*filter_a,*filter_b;
    void *record;
    TaskNode *initial,*secondary,*stage;
    struct BandRamp ramp_a,ramp_b;
};
typedef char BandEventSize[sizeof(struct BandEvent)==28?1:-1];
typedef char BandWorkSize[sizeof(struct BandWork)==404?1:-1];
extern const u8 BandInitialResource[],BandFilterResource[],BandSecondaryResource[],BandStageResource[];
extern const u8 BandPositionResource[];
extern u16 BandDisplayFlags;
extern TaskNode *CreateBandInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupBandInputs(void);
extern TaskNode *PollBandInitial(TaskNode *);
extern TaskNode *CreateBandContinuation(void *,u8,u8,u32,TaskNode *);
extern void *GetBandTarget(void *,u8);
extern void *ProjectBandTarget(void *,s16 *,s16 *,u8);
extern TaskNode *CreateBandSequence(const void *,TaskNode *);
extern void StartBandPosition(const void *,u8,u8,int,int,u32);
extern TaskNode *CreateBandControlChild(u8,u8,u8,const void *,TaskNode *);
extern TaskNode *CreateBandRecordChild(u8,u8,u8,const void *,TaskNode *);
extern void *GetBandBuffer(TaskNode *);
extern void CopyBandHalfwords(const void *,void *,u32);
/* Caller supplies full SIGN16 starts/targets; helper consumes their LOW16. */
extern void InitializeBandRamp(struct BandRamp *,int,int,u16);
extern TaskNode *CreateBandStage(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *CreateBandSecondary(void *,const void *,u32,u32,u32,TaskNode *,u32);
extern TaskNode *CreateBandPalette(const void *,TaskNode *);
extern void AdvanceBandRamp(struct BandRamp *);
extern void PublishBandBuffer(TaskNode *);
extern void UpdateBandPosition(const void *,u8,int,int);
extern u32 IsBandRampComplete(const struct BandRamp *);
extern void ConfigureBandRecordChild(TaskNode *,u8,u8);
extern u32 BandDisplayMask(u8);
extern TaskNode *PollBandPalette(TaskNode *);
extern TaskNode *PollBandContinuation(TaskNode *);
extern TaskNode *PollBandSequence(TaskNode *);
extern TaskNode *PollBandFilter(TaskNode *);
extern TaskNode *PollBandSecondary(TaskNode *);

u32 AdvanceRecordBandRampSequence(TaskNode *,struct BandEvent *,struct BandWork *)
    __asm__("OriginalActionCallback_000FD6E8");
u32 AdvanceRecordBandRampSequence(TaskNode *task,struct BandEvent *event,struct BandWork *work)
{
    switch(event->phase) {
    case 0: {
        u8 count;
        work->variant=event->variant;
        work->record=event->record;
        count=3;
        if(work->variant!=0) count=0;
        work->initial=CreateBandInitial(work->record,BandInitialResource,count,0,0,task);
        break;
    }
    case 1:
        CleanupBandInputs();
        break;
    case 256:
        work->initial=PollBandInitial(work->initial);
        if(work->initial!=0) break;
        work->continuation=CreateBandContinuation(work->record,4,1,(u32)&work->ready,task);
        if(work->continuation==0) event->phase=2;
        else event->phase++;
        break;
    case 257: {
        volatile u8 *low;
        register volatile u8 *low_walk __asm__("r5");
        register volatile u8 *high __asm__("r10");
        register volatile u8 *high_walk __asm__("r12");
        register volatile u8 *high_cursor __asm__("r3");
        register volatile u8 *middle_low __asm__("r8");
        register u32 phase_high_value __asm__("r7");
        u8 row,width,chunk;
        register TaskNode *child_parent __asm__("r0");
        register u32 low_read __asm__("r2");
        register u32 phase_high_read __asm__("r1");
        register u32 middle_high_read __asm__("r0");
        register u32 phase_offset __asm__("r0");
        register u32 middle_offset __asm__("r1");
        register volatile u8 *phase_low_entry __asm__("r1");
        register volatile u8 *phase_high_entry __asm__("r0");
        register volatile u8 *middle_base __asm__("r2");
        register volatile u8 *middle_low_entry __asm__("r0");
        register u32 zero_source __asm__("r1");
        register u32 low_value __asm__("r8");
        register u32 high_value __asm__("r9");
        if(work->ready==0) break;
        if(work->ready==2) {
            event->phase=259;
            break;
        }
        work->target=GetBandTarget(work->record,0);
        work->projected=ProjectBandTarget(work->target,&work->x,&work->y,0);
        work->sequence=CreateBandSequence((const void *)0x0894DA74,task);
        StartBandPosition(BandPositionResource,0,2,work->x,work->y,0);
        work->filter_a=CreateBandControlChild(0,2,0,BandFilterResource,task);
        row=0;
        low=(volatile u8 *)((u32)work+10);
        high=(volatile u8 *)((u32)work+11);
        __asm__ ("add %0,%1,#0" : "=l"(low_walk) : "l"(low));
        low_value=12;
        __asm__ ("mov %0,%1" : "=l"(high_cursor) : "r"(high));
        phase_high_value=16;
        do {
            phase_offset=(u32)row*2;
            __asm__ ("add %0,%1,%2" : "=l"(phase_low_entry)
                : "l"(low_walk), "l"(phase_offset) : "cc");
            /* Original high-register constant overwrites actual byte-read scratch. */
            __asm__ volatile ("ldrb %0,%1\n\tmov %0,%2\n\tstrb %0,%1"
                : "=&l"(low_read), "+m"(*phase_low_entry)
                : "r"(low_value) : "cc");
            __asm__ ("add %0,%1,%2" : "=l"(phase_high_entry)
                : "l"(high_cursor), "l"(phase_offset) : "cc");
            /* Actual high-byte read and store share the original phase cursor. */
            __asm__ volatile ("ldrb %0,%1\n\tstrb %2,%1"
                : "=&l"(phase_high_read), "+m"(*phase_high_entry)
                : "l"(phase_high_value));
            row++;
        } while(row<=63);
        width=11;
        __asm__ ("mov %0,%1" : "=r"(middle_low) : "l"(low));
        /* Original MOV IP,SL copies the live high-row base for middle loop. */
        __asm__ ("mov %0,%1" : "=r"(high_walk) : "r"(high));
        high_value=16;
        do {
            chunk=0;
            do {
                middle_offset=(u32)row*2;
                middle_base=middle_low;
                __asm__ ("add %0,%1,%2" : "=l"(middle_low_entry)
                    : "l"(middle_base), "l"(middle_offset) : "cc");
                __asm__ volatile ("ldrb %0,%1\n\tstrb %2,%1"
                    : "=&l"(low_read), "+m"(*middle_low_entry)
                    : "l"((u32)width));
                /* Original middle-loop LDRB; MOV R0,R9; STRB. */
                __asm__ volatile ("ldrb %0,%1\n\tmov %0,%2\n\tstrb %0,%1"
                    : "=&l"(middle_high_read), "+m"(high_walk[middle_offset])
                    : "r"(high_value) : "cc");
                row++;
                chunk++;
            } while(chunk<=2);
            width--;
        } while(width!=0);
        if(row<=159) {
        low_walk=low;
        /* Actual zero definition and original short R1-to-R8 copy. */
        zero_source=0;
        __asm__ ("mov %0,%1" : "=r"(low_value) : "l"(zero_source));
        __asm__ ("mov %0,%1" : "=l"(high_cursor) : "r"(high));
        phase_high_value=16;
        do {
            phase_offset=(u32)row*2;
            __asm__ ("add %0,%1,%2" : "=l"(phase_low_entry)
                : "l"(low_walk), "l"(phase_offset) : "cc");
            /* Original high-register constant overwrites actual byte-read scratch. */
            __asm__ volatile ("ldrb %0,%1\n\tmov %0,%2\n\tstrb %0,%1"
                : "=&l"(low_read), "+m"(*phase_low_entry)
                : "r"(low_value) : "cc");
            __asm__ ("add %0,%1,%2" : "=l"(phase_high_entry)
                : "l"(high_cursor), "l"(phase_offset) : "cc");
            /* Actual high-byte read and store share the original phase cursor. */
            __asm__ volatile ("ldrb %0,%1\n\tstrb %2,%1"
                : "=&l"(phase_high_read), "+m"(*phase_high_entry)
                : "l"(phase_high_value));
            row++;
        } while(row<=159);
        }
        /* Original parent snapshot is consumed through R0 before R0 becomes arg0. */
        child_parent=task;
        __asm__ ("" : "+r"(child_parent));
        work->filter_b=CreateBandRecordChild(0,16,0,0,child_parent);
        CopyBandHalfwords((const void *)low,GetBandBuffer(work->filter_b),160);
        InitializeBandRamp(&work->ramp_a,work->y,(s16)((u16)work->y-96),96);
        InitializeBandRamp(&work->ramp_b,0,96,32);
        work->timer=64;
        work->stage=CreateBandStage(BandStageResource,1,4,0,task);
        event->phase++;
        break;
    }
    case 258: {
        u32 raw_timer,remaining,mask;
        if(work->timer!=0) {
            raw_timer=(u32)work->timer-1;
            work->timer=raw_timer;
            remaining=(u16)raw_timer;
            if(remaining==0) {
                work->secondary=CreateBandSecondary(work->target,BandSecondaryResource,12,0,12,task,remaining);
                work->palette=CreateBandPalette((const void *)0x089492DC,task);
            }
        } else {
            void *destination;
            int shift;
            AdvanceBandRamp(&work->ramp_b);
            destination=GetBandBuffer(work->filter_b);
            shift=(s16)work->ramp_b.value;
            CopyBandHalfwords((const void *)((u32)work+10+((u32)shift<<1)),destination,
                              (160u-(u32)shift)&0x001FFFFF);
            PublishBandBuffer(work->filter_b);
        }
        AdvanceBandRamp(&work->ramp_a);
        UpdateBandPosition(BandPositionResource,2,work->x,(s16)work->ramp_a.value);
        if((u8)IsBandRampComplete(&work->ramp_a)==0) break;
        if((u8)IsBandRampComplete(&work->ramp_b)==0) break;
        ConfigureBandRecordChild(work->filter_b,0,16);
        mask=BandDisplayMask(2);
        BandDisplayFlags&=~mask;
        event->phase++;
        break;
    }
    case 259:
        work->palette=PollBandPalette(work->palette);
        if(work->palette!=0) break;
        work->continuation=PollBandContinuation(work->continuation);
        if(work->continuation!=0) break;
        work->sequence=PollBandSequence(work->sequence);
        if(work->sequence!=0) break;
        work->filter_a=PollBandFilter(work->filter_a);
        if(work->filter_a!=0) break;
        work->filter_b=PollBandFilter(work->filter_b);
        if(work->filter_b!=0) break;
        work->secondary=PollBandSecondary(work->secondary);
        if(work->secondary==0) event->phase=2;
        break;
    }
    return 0;
}
__asm__(".global CreateBandInitial\n.thumb_set CreateBandInitial,0x80e03f9");
__asm__(".global CleanupBandInputs\n.thumb_set CleanupBandInputs,0x80d38b5");
__asm__(".global PollBandInitial\n.thumb_set PollBandInitial,0x80e05dd");
__asm__(".global CreateBandContinuation\n.thumb_set CreateBandContinuation,0x80fde59");
__asm__(".global GetBandTarget\n.thumb_set GetBandTarget,0x80dd4a5");
__asm__(".global ProjectBandTarget\n.thumb_set ProjectBandTarget,0x80dd749");
__asm__(".global CreateBandSequence\n.thumb_set CreateBandSequence,0x80d3e9d");
__asm__(".global StartBandPosition\n.thumb_set StartBandPosition,0x80d7221");
__asm__(".global CreateBandControlChild\n.thumb_set CreateBandControlChild,0x80d979d");
__asm__(".global CreateBandRecordChild\n.thumb_set CreateBandRecordChild,0x80d9a25");
__asm__(".global GetBandBuffer\n.thumb_set GetBandBuffer,0x80d9b09");
__asm__(".global CopyBandHalfwords\n.thumb_set CopyBandHalfwords,0x814186d");
__asm__(".global InitializeBandRamp\n.thumb_set InitializeBandRamp,0x80e0609");
__asm__(".global CreateBandStage\n.thumb_set CreateBandStage,0x80dfd8d");
__asm__(".global CreateBandSecondary\n.thumb_set CreateBandSecondary,0x80dcfe5");
__asm__(".global CreateBandPalette\n.thumb_set CreateBandPalette,0x80d4705");
__asm__(".global AdvanceBandRamp\n.thumb_set AdvanceBandRamp,0x80e064d");
__asm__(".global PublishBandBuffer\n.thumb_set PublishBandBuffer,0x80d9b99");
__asm__(".global UpdateBandPosition\n.thumb_set UpdateBandPosition,0x80d7469");
__asm__(".global IsBandRampComplete\n.thumb_set IsBandRampComplete,0x80e0691");
__asm__(".global ConfigureBandRecordChild\n.thumb_set ConfigureBandRecordChild,0x80d9add");
__asm__(".global BandDisplayMask\n.thumb_set BandDisplayMask,0x80035a9");
__asm__(".global PollBandPalette\n.thumb_set PollBandPalette,0x80d4775");
__asm__(".global PollBandContinuation\n.thumb_set PollBandContinuation,0x80fdebd");
__asm__(".global PollBandSequence\n.thumb_set PollBandSequence,0x80d3f09");
__asm__(".global PollBandFilter\n.thumb_set PollBandFilter,0x80d9b65");
__asm__(".global PollBandSecondary\n.thumb_set PollBandSecondary,0x80dba5d");
__asm__(".global BandInitialResource\n.set BandInitialResource,0x839d71c");
__asm__(".global BandFilterResource\n.set BandFilterResource,0x839d740");
__asm__(".global BandSecondaryResource\n.set BandSecondaryResource,0x839d744");
__asm__(".global BandStageResource\n.set BandStageResource,0x839d758");
__asm__(".global BandPositionResource\n.set BandPositionResource,0x88f5adc");
__asm__(".global BandDisplayFlags\n.set BandDisplayFlags,0x03000940");
