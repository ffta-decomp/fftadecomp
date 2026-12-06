#define ADDRESS_0839E7C4 0x0839E7C4
#define ADDRESS_0839E7F4 0x0839E7F4
#define ADDRESS_0839E83C 0x0839E83C
#define ADDRESS_0839E86C 0x0839E86C
#define ADDRESS_0839E880 0x0839E880
#define ADDRESS_0839E888 0x0839E888

#include "ffta/types.h"
typedef struct TaskNode TaskNode;

struct SequenceEvent179 {
    u16 phase;
    u8 unknown02[2];
    void *record;
    u8 unknown08[14];
    u16 variant;
    u8 unknown18[4];
};
struct SequenceWork179 {
    s16 x, y;
    u16 timer;
    u8 variant, direction, relative_direction;
    u8 unknown09[3];
    void *actor;
    void *target;
    void *target_cell;
    void *record;
    TaskNode *initial;
    void *resources[2];
    u8 unknown28[4];
    TaskNode *projected;
    TaskNode *motion;
    TaskNode *stage;
};
typedef char Work179MustBe56[sizeof(struct SequenceWork179)==56?1:-1];
typedef char Event179MustBe28[sizeof(struct SequenceEvent179)==28?1:-1];

extern TaskNode *CreateInitial179(void *,const void *,u8,u8,const s16 *,TaskNode *);
extern void CleanupDefinitionInputs179(void);
extern TaskNode *PollInitial179(TaskNode *);
extern u32 IsDefinitionBlocked179(void *);
extern void *GetFirstActor179(void *);
extern void ApplyCurrentValue179(void *,u16);
extern s32 ReadDirection179(void *);
extern void ProjectPosition179(void *,s16 *,s16 *);
/* These declarations preserve the full signed argument carriers.  The
 * existing positioned factory stores only LOW16(y) and LOW8(flags). */
extern TaskNode *CreateProjected179(s32,s32,s32,u32,u32,void *,const void *,TaskNode *);
extern void SetProjectedFlag179(TaskNode *,u8);
extern TaskNode *CreateStage179(const void *,u8,u16,u16,TaskNode *);
extern TaskNode *PollProjected179(TaskNode *);
/* The action helper consumes LOW8(direction); this site supplies SIGN8. */
extern void ApplyActorAction179(void *,s32,u8);
extern void *GetTargetCell179(void *,u8);
extern void *ReadTargetCell179(void *);
extern u8 RelativeDirection179(void *,void *);
extern void TouchTarget179(void *);
extern u32 TestTarget179(void *);
extern void StartProjected179(TaskNode *);
extern void SetResourcePhase179(void *,u32);
extern void ReleaseResources179(void **,u16);
extern TaskNode *CreateMotion179(void *,const void *,u8,u16,u16,TaskNode *,u16);
extern u32 PollActor179(void *);
extern TaskNode *PollMotion179(TaskNode *);

u32 AdvanceDefinition179ActionTimeline(TaskNode *,struct SequenceEvent179 *,struct SequenceWork179 *)
    __asm__("OriginalAuthoredSequence_001004B8");
u32 AdvanceDefinition179ActionTimeline(TaskNode *task,struct SequenceEvent179 *event,
                                     struct SequenceWork179 *work)
{
    s16 screen_x, screen_y;
    switch(event->phase) {
    case 0: {
        u8 count;
        work->variant=event->variant;
        work->record=event->record;
        count=4;
        if(work->variant!=0) count=0;
        work->initial=CreateInitial179(work->record,(const void *)ADDRESS_0839E7C4,
                                      count,0,0,task);
        break;
    }
    case 1:
        CleanupDefinitionInputs179();
        break;
    case 256:
        work->initial=PollInitial179(work->initial);
        if(work->initial!=0) break;
        if((u8)IsDefinitionBlocked179(work->record)!=0) {
            event->phase=2;
            break;
        }
        work->actor=GetFirstActor179(work->record);
        ApplyCurrentValue179(work->actor,140);
        work->direction=ReadDirection179(work->actor);
        ProjectPosition179(work->actor,&screen_x,&screen_y);
        work->projected=CreateProjected179(screen_x,screen_y,0,1,3,
                                          work->resources,(const void *)ADDRESS_0839E7F4,task);
        if(work->direction>1) SetProjectedFlag179(work->projected,1);
        work->stage=CreateStage179((const void *)ADDRESS_0839E880,1,4,0,task);
        event->phase++;
        break;
    case 257:
        work->projected=PollProjected179(work->projected);
        if(work->projected!=0) break;
        ApplyActorAction179(work->actor,(s8)work->direction,1);
        work->timer=10;
        event->phase++;
        break;
    case 258:
        work->timer--;
        if(work->timer!=0) break;
        work->target_cell=GetTargetCell179(work->record,0);
        work->target=ReadTargetCell179(work->target_cell);
        work->direction=ReadDirection179(work->target);
        work->relative_direction=RelativeDirection179(work->actor,work->target);
        TouchTarget179(work->target);
        ProjectPosition179(work->target,&work->x,&work->y);
        work->timer=20;
        event->phase++;
        break;
    case 259:
        work->timer--;
        if(work->timer!=0) break;
        if((u8)TestTarget179(work->target_cell)==0) {
            event->phase=263;
            break;
        }
        work->projected=CreateProjected179(work->x,work->y,0,1,2,
                                          work->resources,(const void *)ADDRESS_0839E83C,task);
        if(work->relative_direction>1) SetProjectedFlag179(work->projected,1);
        StartProjected179(work->projected);
        work->timer=6;
        work->stage=CreateStage179((const void *)ADDRESS_0839E888,1,4,0,task);
        event->phase++;
        break;
    case 260: {
        register u32 phase __asm__("r6");
        u32 timer, one;
        u8 index;
        register void **resources __asm__("r8");
        timer=(u32)work->timer-1;
        work->timer=timer;
        one=1;
        /* Materialize the original shared ONE before its working copy.
         * The working value is copied from this real carrier, then XORed;
         * the original ONE separately survives for the later AND. */
        __asm__("" : "+r"(one) : "r"(timer));
        phase=one;
        __asm__("" : "+r"(phase) : "r"(one), "r"(timer));
        phase^=timer;
        resources=work->resources;
        /* Actual pre-mask array address is retained in R8 through the loop.
         * The ordinary event pointer is not fixed to the frame-pointer R7. */
        __asm__("" : "+r"(resources) : "r"(phase));
        phase&=one;
        for(index=0;index<=1;index++) {
            void *resource=resources[index];
            if(resource!=0) SetResourcePhase179(resource,phase);
        }
        if(work->timer!=0) break;
        work->timer=18;
        event->phase++;
        break;
    }
    case 261:
        work->timer--;
        if(work->timer!=0) break;
        work->timer=6;
        event->phase++;
        break;
    case 262: {
        u32 phase, timer;
        u8 index;
        void **scan_resources;
        register void **release_resources __asm__("r8");
        timer=(u32)work->timer-1;
        work->timer=timer;
        phase=1;
        scan_resources=work->resources;
        phase&=timer;
        index=0;
        release_resources=scan_resources;
        /* Original 10074A/752 has a scan base and a separately retained
         * release consumer before the loop.  Both are initialized real
         * addresses; the empty annotation emits no instruction. */
        __asm__("" : "+r"(release_resources) : "r"(scan_resources));
        for(;index<=1;index++) {
            if(scan_resources[index]!=0) SetResourcePhase179(scan_resources[index],phase);
        }
        if(work->timer!=0) break;
        ReleaseResources179(release_resources,2);
        event->phase++;
        break;
    }
    case 263:
        work->motion=CreateMotion179(work->target_cell,(const void *)ADDRESS_0839E86C,
                                    12,0,4,task,0);
        work->timer=80;
        event->phase++;
        break;
    case 264:
        work->timer--;
        if(work->timer!=0) break;
        TouchTarget179(work->target);
        event->phase++;
        break;
    case 265:
        if((u8)PollActor179(work->actor)==0) break;
        work->motion=PollMotion179(work->motion);
        if(work->motion==0) event->phase=2;
        break;
    }
    return 0;
}



/* The registered native envelope owns two trailing zero alignment bytes.
 * This directive supplies data alignment only, outside the 822-byte FUNC. */
__asm__(".balign 4, 0");
