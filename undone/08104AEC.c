typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct TaskNode TaskNode;
struct GridWaveEvent {
    u16 phase,unknown02;
    void *record;
    u32 word8,word12,word16;
    u16 definition,variant;
    u32 word24;
};
union GridWavePoint {u32 packed;s16 coordinate[2];};
struct GridWaveWork {
    u8 variant,orientation,count,ordinal;
    u16 timer;
    u8 origin_x,origin_z,unknown08[8];
    void *target;
    TaskNode *children[5],*initial;
    void *record;
    TaskNode *secondaries[4],*stage;
};
typedef char GridWaveEventSize[sizeof(struct GridWaveEvent)==28?1:-1];
typedef char GridWavePointSize[sizeof(union GridWavePoint)==4?1:-1];
typedef char GridWaveWorkSize[sizeof(struct GridWaveWork)==68?1:-1];
extern const u8 GridWaveInitialResource[],GridWaveFirstStage[],GridWaveChildrenStage[],GridWaveSecondaryResource[];
extern void *GetGridWaveActor(void *);
extern int ReadGridWaveActorDirection(void *);
extern void ReadGridWaveActorPosition(void *,s16 *,s16 *,s16 *);
extern u32 IsGridWaveCellPopulated(u32,u32);
extern u8 ReadGridWaveCellFlags(u32,u32);
extern u32 ReadGridWaveCellHeight(u8,u8);
extern void ProjectGridWaveMapPoint(s16,s16,s16,s16 *,s16 *,s16 *);
extern void ProjectGridWaveBattlePoint(s16,s16,s16,u16 *,u16 *,u16 *);
extern TaskNode *CreateGridWaveInitial(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern u32 CountGridWaveRows(void *);
extern void *GetGridWaveRow(void *,u8);
extern void RefreshGridWaveActorDirection(void *);
extern void CleanupGridWaveInputs(void);
extern TaskNode *PollGridWaveInitial(TaskNode *);
extern u32 CountGridWaveTargets(void *,u8);
extern TaskNode *CreateGridWaveStage(const void *,u8,u16,u16,TaskNode *);
extern u32 RequestGridWaveScreenTransition(int,int,u16);
extern u32 GridWaveChild(TaskNode *,struct GridWaveEvent *,void *);
extern TaskNode *CreateGridWaveChild(u32 (*)(TaskNode *,struct GridWaveEvent *,void *),u32,struct GridWaveEvent *,TaskNode *);
extern u32 PollGridWaveChildren(TaskNode **,u16);
extern u32 IsGridWaveBusy(void);
extern void *GetGridWaveTarget(void *,u8);
extern void *ReadGridWaveDefinitionObject(void *);
extern u32 ApplyGridWaveObjectBounds(void *);
extern u32 PollGridWaveSecondaries(TaskNode **,u16);
extern TaskNode *CreateGridWaveSecondary(void *,const void *,u32,u32,u32,TaskNode *,u32);

u32 AdvanceGridEndpointTargetWave(TaskNode *,struct GridWaveEvent *,struct GridWaveWork *)
    __asm__("OriginalActionCallback_00104AEC");
u32 AdvanceGridEndpointTargetWave(TaskNode *task,struct GridWaveEvent *event,struct GridWaveWork *work)
{
    u16 grid_x,grid_height,grid_z;
    s16 world_x,world_height,world_z;
    struct GridWaveEvent child_event;
    s16 far_world_x,far_world_height,far_world_z,far_grid_x,far_grid_height,far_grid_z;
    union GridWavePoint initial_point;
    u16 entry_phase=event->phase;
    switch(entry_phase) {
    case 0: {
        u16 variant;
        u32 initial_count,row_count;
        void *actor;
        u8 index;
        variant=event->variant;
        work->variant=variant;
        work->record=event->record;
        initial_count=2;
        if((u8)variant!=0) initial_count=0;
        actor=GetGridWaveActor(work->record);
        work->orientation=ReadGridWaveActorDirection(actor);
        ReadGridWaveActorPosition(actor,(s16 *)&grid_x,(s16 *)&grid_height,(s16 *)&grid_z);
        work->origin_x=grid_x;
        work->origin_z=grid_z;
        if(work->orientation==0 || work->orientation==2) {
            work->orientation=entry_phase;
            grid_z=entry_phase;
            while((s16)grid_z<=15 && (u8)IsGridWaveCellPopulated((u8)grid_x,(u8)grid_z)==0)
                grid_z++;
            world_z=grid_z;
            while(world_z<=15 && (ReadGridWaveCellFlags((u8)grid_x,(u8)world_z)&8)!=0)
                world_z++;
            grid_height=(u8)ReadGridWaveCellHeight((u8)grid_x,(u8)world_z);
        } else {
            work->orientation=1;
            grid_x=entry_phase;
            while((s16)grid_x<=15 && (u8)IsGridWaveCellPopulated((u8)grid_x,(u8)grid_z)==0)
                grid_x++;
            world_x=grid_x;
            while(world_x<=15 && (ReadGridWaveCellFlags((u8)world_x,(u8)grid_z)&8)!=0)
                world_x++;
            grid_height=(u8)ReadGridWaveCellHeight((u8)world_x,(u8)grid_z);
        }
        ProjectGridWaveMapPoint((s16)grid_x,(s16)grid_height,(s16)grid_z,&world_x,&world_height,&world_z);
        ProjectGridWaveBattlePoint(world_x,world_height,world_z,&grid_x,&grid_height,&grid_z);
        initial_point.packed=(u32)(u16)(grid_x-120)|((u32)(u16)(grid_height-96)<<16);
        work->initial=CreateGridWaveInitial(work->record,GridWaveInitialResource,initial_count,6,
                                               initial_point.coordinate,task);
        row_count=CountGridWaveRows(work->record);
        work->count=row_count;
        index=0;
        if((u8)row_count!=0) {
            do {
                actor=GetGridWaveRow(work->record,index);
                RefreshGridWaveActorDirection(actor);
                index++;
            } while(index<work->count);
        }
        work->timer=30;
        break;
    }
    case 1:
        CleanupGridWaveInputs();
        break;
    case 256:
        work->initial=PollGridWaveInitial(work->initial);
        if(work->initial!=0) break;
        if((u8)CountGridWaveTargets(work->record,0)==0) {
            event->phase=2;
            break;
        }
        work->timer--;
        if(work->timer!=0) break;
        work->stage=CreateGridWaveStage(GridWaveFirstStage,1,4,0,task);
        work->timer=30;
        event->phase++;
        break;
    case 257: {
        struct GridWaveEvent *child_event_out;
        TaskNode **children;
        u8 index;
        work->timer--;
        if(work->timer!=0) break;
        far_grid_x=work->origin_x;
        far_grid_z=work->origin_z;
        if(work->orientation==0) {
            far_grid_z=15;
            child_event_out=&child_event;
            children=work->children;
            while(far_grid_z>=0 && (u8)IsGridWaveCellPopulated((u8)far_grid_x,(u8)far_grid_z)==0)
                far_grid_z--;
            far_world_z=15;
            while(far_world_z>=0 && (ReadGridWaveCellFlags((u8)far_grid_x,(u8)far_world_z)&9)!=0)
                far_world_z--;
            far_grid_height=(u8)ReadGridWaveCellHeight((u8)far_grid_x,(u8)far_world_z);
        } else {
            far_grid_x=15;
            child_event_out=&child_event;
            children=work->children;
            while(far_grid_x>=0 && (u8)IsGridWaveCellPopulated((u8)far_grid_x,(u8)far_grid_z)==0)
                far_grid_x--;
            far_world_x=15;
            while(far_world_x>=0 && (ReadGridWaveCellFlags((u8)far_world_x,(u8)far_grid_z)&9)!=0)
                far_world_x--;
            far_grid_height=(u8)ReadGridWaveCellHeight((u8)far_world_x,(u8)far_grid_z);
        }
        ProjectGridWaveMapPoint(far_grid_x,far_grid_height,far_grid_z,
                                  &far_world_x,&far_world_height,&far_world_z);
        ProjectGridWaveBattlePoint(far_world_x,far_world_height,far_world_z,
                                     (u16 *)&far_grid_x,(u16 *)&far_grid_height,(u16 *)&far_grid_z);
        far_grid_x=(s16)((u16)far_grid_x-120);
        far_grid_height=(s16)((u16)far_grid_height-96);
        RequestGridWaveScreenTransition(far_grid_x,far_grid_height,200);
        index=0;
        do {
            TaskNode *created;
            TaskNode **destination;
            child_event_out->definition=index;
            child_event_out->variant=work->orientation;
            created=CreateGridWaveChild(GridWaveChild,40,child_event_out,task);
            destination=children+index;
            *destination=created;
            index++;
        } while(index<=4);
        work->stage=CreateGridWaveStage(GridWaveChildrenStage,1,4,0,task);
        event->phase++;
        break;
    }
    case 258:
        if((u8)PollGridWaveChildren(work->children,5)==0) break;
        if((u8)IsGridWaveBusy()!=0) break;
        work->timer=40;
        event->phase++;
        break;
    case 259:
        work->timer--;
        if(work->timer!=0) break;
        work->target=GetGridWaveTarget(work->record,work->ordinal);
        ApplyGridWaveObjectBounds(ReadGridWaveDefinitionObject(work->target));
        event->phase++;
        /* The selected target enters the busy/publish stage in this call. */
    case 260: {
        TaskNode **secondary_base,*created,**destination;
        u32 ordinal,flags;
        u8 next;
        if((u8)IsGridWaveBusy()!=0) break;
        secondary_base=work->secondaries;
        PollGridWaveSecondaries(secondary_base,4);
        ordinal=work->ordinal;
        flags=2;
        if((ordinal&1)!=0) flags=4;
        created=CreateGridWaveSecondary(work->target,GridWaveSecondaryResource,
                                           (u8)(12-(ordinal&6)),8,flags|8,task,10);
        destination=secondary_base+(work->ordinal&3);
        *destination=created;
        next=work->ordinal+1;
        work->ordinal=next;
        if(next==work->count) event->phase++;
        else {
            work->timer=40;
            event->phase=259;
        }
        break;
    }
    case 261:
        if((u8)PollGridWaveSecondaries(work->secondaries,4)!=0) event->phase=2;
        break;
    }
    return 0;
}
__asm__(".global GetGridWaveActor\n.thumb_set GetGridWaveActor,0x80dd47d");
__asm__(".global ReadGridWaveActorDirection\n.thumb_set ReadGridWaveActorDirection,0x80dbc89");
__asm__(".global ReadGridWaveActorPosition\n.thumb_set ReadGridWaveActorPosition,0x80dbd79");
__asm__(".global IsGridWaveCellPopulated\n.thumb_set IsGridWaveCellPopulated,0x801cc7d");
__asm__(".global ReadGridWaveCellFlags\n.thumb_set ReadGridWaveCellFlags,0x801cd09");
__asm__(".global ReadGridWaveCellHeight\n.thumb_set ReadGridWaveCellHeight,0x801cc19");
__asm__(".global ProjectGridWaveMapPoint\n.thumb_set ProjectGridWaveMapPoint,0x801ca79");
__asm__(".global ProjectGridWaveBattlePoint\n.thumb_set ProjectGridWaveBattlePoint,0x801c919");
__asm__(".global CreateGridWaveInitial\n.thumb_set CreateGridWaveInitial,0x80e03f9");
__asm__(".global CountGridWaveRows\n.thumb_set CountGridWaveRows,0x80dd495");
__asm__(".global GetGridWaveRow\n.thumb_set GetGridWaveRow,0x80dd4b5");
__asm__(".global RefreshGridWaveActorDirection\n.thumb_set RefreshGridWaveActorDirection,0x80de269");
__asm__(".global CleanupGridWaveInputs\n.thumb_set CleanupGridWaveInputs,0x80d38b5");
__asm__(".global PollGridWaveInitial\n.thumb_set PollGridWaveInitial,0x80e05dd");
__asm__(".global CountGridWaveTargets\n.thumb_set CountGridWaveTargets,0x80d8859");
__asm__(".global CreateGridWaveStage\n.thumb_set CreateGridWaveStage,0x80dfd8d");
__asm__(".global RequestGridWaveScreenTransition\n.thumb_set RequestGridWaveScreenTransition,0x801bb0d");
__asm__(".global GridWaveChild\n.thumb_set GridWaveChild,0x810493d");
__asm__(".global CreateGridWaveChild\n.thumb_set CreateGridWaveChild,0x8005b6d");
__asm__(".global PollGridWaveChildren\n.thumb_set PollGridWaveChildren,0x80e0571");
__asm__(".global IsGridWaveBusy\n.thumb_set IsGridWaveBusy,0x80d8b4d");
__asm__(".global GetGridWaveTarget\n.thumb_set GetGridWaveTarget,0x80dd4a5");
__asm__(".global ReadGridWaveDefinitionObject\n.thumb_set ReadGridWaveDefinitionObject,0x80dd4c5");
__asm__(".global ApplyGridWaveObjectBounds\n.thumb_set ApplyGridWaveObjectBounds,0x80db839");
__asm__(".global PollGridWaveSecondaries\n.thumb_set PollGridWaveSecondaries,0x80dbab9");
__asm__(".global CreateGridWaveSecondary\n.thumb_set CreateGridWaveSecondary,0x80dcfe5");
__asm__(".global GridWaveInitialResource\n.set GridWaveInitialResource,0x839f720");
__asm__(".global GridWaveFirstStage\n.set GridWaveFirstStage,0x839f74c");
__asm__(".global GridWaveChildrenStage\n.set GridWaveChildrenStage,0x839f754");
__asm__(".global GridWaveSecondaryResource\n.set GridWaveSecondaryResource,0x839f738");
__asm__(".balign 4,0");
