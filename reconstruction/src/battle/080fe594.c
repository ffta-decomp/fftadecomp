typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct TaskNode TaskNode;
struct IndexedSequenceEvent {
    u16 phase,unknown02;
    void *record;
    u8 unknown08[12];
    u16 definition,variant;
    u8 unknown18[4];
};
struct IndexedStageData { u32 unknown0; u16 parameter; u8 unknown6[2]; };
struct IndexedSequenceWork {
    u16 unknown00;
    s16 x,y;
    u8 index,unknown07,variant,unknown09[3];
    void *projected;
    u8 positioned_output[16];
    TaskNode *positioned;
    void *resource;
    TaskNode *sequence,*initial;
    void *record;
    TaskNode *secondary,*stage;
    struct IndexedStageData stage_data;
};
typedef char IndexedWorkSize[sizeof(struct IndexedSequenceWork)==68?1:-1];
typedef char IndexedEventSize[sizeof(struct IndexedSequenceEvent)==28?1:-1];
extern const u8 IndexedInitialCounts[],IndexedPositionedIds[],IndexedSecondaryParameters[];
extern const void *IndexedInitialResources[],*IndexedPositionedSequences[],*IndexedResourceDescriptors[];
extern const void *IndexedSequences[],*IndexedSecondarySequences[];
extern const u16 IndexedResourceValues[],IndexedStageParameters[];
extern void (*IndexedStageInitializer)(void *,u32);
extern u16 IndexedDisplayFlags;
extern TaskNode *CreateIndexedInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern TaskNode *PollIndexedInitial(TaskNode *);
extern u32 CountIndexedTargets(void *,u8);
extern void *GetIndexedTarget(void *,u8);
extern void *ProjectIndexedTarget(void *,s16 *,s16 *,u8);
extern u32 ReadIndexedProjectedActorFlag(const void *);
extern TaskNode *CreateIndexedPositioned(int,int,int,u8,u32,void *,const void *,TaskNode *);
extern void ConfigureIndexedResourceCoordinates(u8,u8,u16,s16,s16);
extern void *CreateIndexedResource(u8,const void *,u16,u8);
extern u32 IndexedDisplayMask(u8);
extern TaskNode *CreateIndexedSequence(const void *,TaskNode *);
extern TaskNode *CreateIndexedSecondary(void *,const void *,u32,u32,u32,TaskNode *,u32);
extern TaskNode *CreateIndexedStage(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *PollIndexedSequence(TaskNode *);
extern void *PollIndexedResource(void *,u8);
extern TaskNode *PollIndexedPositioned(TaskNode *);
extern TaskNode *PollIndexedSecondary(TaskNode *);

u32 AdvanceIndexedActorResourceSequence(TaskNode *,struct IndexedSequenceEvent *,struct IndexedSequenceWork *)
    __asm__("OriginalActionCallback_000FE594");
u32 AdvanceIndexedActorResourceSequence(TaskNode *task,struct IndexedSequenceEvent *event,
                                        struct IndexedSequenceWork *work)
{
    switch(event->phase) {
    case 0: {
        u8 count;
        u32 raw_variant;
        const u8 *count_source;
        const void *const *initial_source;
        const u16 *stage_source;
        work->index=(u8)event->definition+110;
        raw_variant=event->variant;
        work->variant=raw_variant;
        work->record=event->record;
        count_source=IndexedInitialCounts;
        __asm__("" : : "r"(count_source),"r"(raw_variant));
        count=*(const u8 *)((u32)count_source+(u32)work->index);
        if((u8)raw_variant!=0) count=0;
        initial_source=IndexedInitialResources;
        __asm__("" : : "r"(initial_source));
        work->initial=CreateIndexedInitial(work->record,
            *(const void **)((u32)initial_source+(u32)work->index*4),count,1,0,task);
        IndexedStageInitializer(&work->stage_data,8);
        stage_source=IndexedStageParameters;
        __asm__("" : : "r"(stage_source));
        work->stage_data.parameter=*(const u16 *)((u32)stage_source+(u32)work->index*2);
        break;
    }
    case 1:
        break;
    case 256: {
        void *target;
        u32 mask,secondary_flags;
        const void *const *descriptor_source;
        const void *const *sequence_source,*const *secondary_source;
        const u16 *value_source;
        const void *descriptor;
        u32 resource_index,resource_value;
        register u32 control __asm__("r1");
        work->initial=PollIndexedInitial(work->initial);
        if(work->initial!=0) break;
        if((u8)CountIndexedTargets(work->record,0)==0) {
            event->phase=2;
            break;
        }
        target=GetIndexedTarget(work->record,0);
        work->projected=ProjectIndexedTarget(target,&work->x,&work->y,0);
        if((u8)ReadIndexedProjectedActorFlag(work->projected)!=0) work->y-=8;
        work->positioned=CreateIndexedPositioned(work->x,work->y,0,1,
            ({ const u8 *ids_base=IndexedPositionedIds;
               __asm__("" : : "r"(ids_base));
               *(const u8 *)((u32)ids_base+(u32)work->index); }),work->positioned_output,
            ({ const void *const *positioned_source=IndexedPositionedSequences;
               __asm__("" : : "r"(positioned_source));
               *(const void **)((u32)positioned_source+(u32)work->index*4); }),task);
        ConfigureIndexedResourceCoordinates(0,2,0,work->x,work->y);
        descriptor_source=IndexedResourceDescriptors;
        __asm__("" : : "r"(descriptor_source));
        resource_index=work->index;
        descriptor=*(const void **)((u32)descriptor_source+resource_index*4);
        value_source=IndexedResourceValues;
        __asm__("" : : "r"(value_source),"r"(resource_index));
        resource_value=*(const u16 *)((u32)value_source+resource_index*2);
        work->resource=CreateIndexedResource(0,descriptor,resource_value,6);
        mask=IndexedDisplayMask(2);
        control=IndexedDisplayFlags;
        __asm__("" : "+r"(control));
        control|=mask;
        IndexedDisplayFlags=control;
        sequence_source=IndexedSequences;
        __asm__("" : : "r"(sequence_source));
        work->sequence=CreateIndexedSequence(
            *(const void **)((u32)sequence_source+(u32)work->index*4),task);
        secondary_flags=2;
        if(work->index!=1) secondary_flags=10;
        secondary_source=IndexedSecondarySequences;
        __asm__("" : : "r"(secondary_source));
        work->secondary=CreateIndexedSecondary(target,
            *(const void **)((u32)secondary_source+(u32)work->index*4),12,
            *(const u8 *)((u32)IndexedSecondaryParameters+(u32)work->index),secondary_flags,task,
            *(const u8 *)((u32)IndexedSecondaryParameters+(u32)work->index));
        work->stage=CreateIndexedStage(&work->stage_data,1,20,0,task);
        event->phase++;
        break;
    }
    case 257: {
        u32 mask;
        work->sequence=PollIndexedSequence(work->sequence);
        if(work->sequence!=0) break;
        work->resource=PollIndexedResource(work->resource,0);
        if(work->resource!=0) break;
        mask=IndexedDisplayMask(2);
        IndexedDisplayFlags&=~mask;
        work->positioned=PollIndexedPositioned(work->positioned);
        if(work->positioned!=0) break;
        work->secondary=PollIndexedSecondary(work->secondary);
        if(work->secondary==0) event->phase=2;
        break;
    }
    }
    return 0;
}
