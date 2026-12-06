/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081120CC.c
 * Original SHA-256: c39bafb18d4fa82c4b3abc5bdc12c88bc863f353c03681cfcf3379f98400eb1c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"
/* Target 0x081120CC..0x08112360, 660 bytes including literal pools. */
typedef struct {
    u32 unknown_00;
    void *argument;
    u32 unknown_08[5];
} SchedulerDescriptor;
typedef struct {
    u16 counter;
    u16 unknown_02;
    u32 unknown_04;
    void *argument;
    void *jitter_child;
    void *offset_child;
    void *ellipse_child;
    void *removal_child;
    s16 edge_motion[6];
    u16 motion_28[6];
    u16 radius_motion[6];
    void *auxiliary_task;
    void *first_mask_task;
    void *second_mask_task;
    void *stage_task;
} State;
typedef struct {
    u16 phase;
    u16 unknown_02;
    void *argument;
} Event;
extern void *CreateDefinitionObjectTask(int,int,int,void *) __asm__("func_080DAB84");
extern void SetDefinitionTaskFlagFour(void *,int) __asm__("func_080D9BA8");
extern void *CreateDefinitionAuxiliaryTask(const void *,void *) __asm__("func_080D3E9C");
extern void ReleaseOwnedEffectTask(void *) __asm__("func_080D3EFC");
extern void InitializeDefinitionRamp(void *,int,int,int) __asm__("func_080E0608");
extern void AdvanceDefinitionRamp(void *) __asm__("func_080E064C");
extern void DrawDefinitionTaskRegion(void *,int,int,int,int,int) __asm__("func_080DABC4");
extern void ClearDefinitionTaskDrawingBuffer(void *) __asm__("func_080DADFC");
extern void DrawDefinitionTaskCircle(void *,int,int,int) __asm__("func_080DAC40");
typedef void SchedulerCallback(void);
extern void *CreateTaskInCurrentGroup(SchedulerCallback *,int,SchedulerDescriptor *,void *) __asm__("func_08005B6C");
extern void *CreateDefinitionStageTask(const void *,int,int,int,void *) __asm__("func_080DFD8C");
extern void *PollAndReleaseDefinitionChild(void *) __asm__("func_080E051C");
extern void *PollAndReleaseDefinitionObjectTask(void *) __asm__("func_080D9B64");
extern void StepShortJitterDefinitionObject(void) __asm__("func_08111C7C");
extern void StepFiveOffsetObjectMotion(void) __asm__("func_08111D50");
extern void StepStaggeredEllipseWindowTransition(void) __asm__("func_08111DE8");
extern void StepStaggeredDefinitionObjectRemoval(void) __asm__("func_08111F60");
extern const u8 gPairedMaskAuxiliarySequence[] __asm__("data_0894DBDC");
extern const u8 gPairedMaskStageSequence[] __asm__("data_083A33CC");
enum PairedMaskObjectTransitionPhase {
    MASK_OBJECT_TRANSITION_INITIALIZE = 0,
    MASK_OBJECT_TRANSITION_IDLE = 1,
    MASK_OBJECT_TRANSITION_DRAW_INITIAL_MASKS = 0x100,
    MASK_OBJECT_TRANSITION_WAIT_CHILDREN = 0x101,
    MASK_OBJECT_TRANSITION_START_REMOVAL = 0x102,
    MASK_OBJECT_TRANSITION_WAIT_RELEASES = 0x103,
    MASK_OBJECT_TRANSITION_COMPLETE = 2
};

int StepPairedMaskAndObjectTransition(void *owner, Event *event, State *state) __asm__("func_081120CC");
int StepPairedMaskAndObjectTransition(void *owner, Event *event, State *state)
{
    SchedulerDescriptor first, second;
    switch (event->phase) {
    case MASK_OBJECT_TRANSITION_INITIALIZE:
        state->argument=event->argument;
        state->first_mask_task=CreateDefinitionObjectTask(1,0,240,owner);
        state->second_mask_task=CreateDefinitionObjectTask(0,0,0,owner);
        SetDefinitionTaskFlagFour(state->first_mask_task,1);
        SetDefinitionTaskFlagFour(state->second_mask_task,1);
        g_control_flags_03000940.win0h_hi=0;
        g_control_flags_03000940.win0h_lo=0;
        g_control_flags_03000940.win0v_hi=0;
        g_control_flags_03000940.win0v_lo=160;
        g_control_flags_03000940.win1h_hi=0;
        g_control_flags_03000940.win1h_lo=0;
        g_control_flags_03000940.win1v_hi=0;
        g_control_flags_03000940.win1v_lo=160;
        g_control_flags_03000940.winin_lo=63;
        g_control_flags_03000940.winin_hi=63;
        g_control_flags_03000940.winout_lo=31;
        g_control_flags_03000940.display |= 0x6000;
        state->auxiliary_task=CreateDefinitionAuxiliaryTask(gPairedMaskAuxiliarySequence,owner);
        InitializeDefinitionRamp(state->edge_motion,12,0,4);
        InitializeDefinitionRamp(state->radius_motion,40,12,4);
        break;
    case MASK_OBJECT_TRANSITION_IDLE: break;
    case MASK_OBJECT_TRANSITION_DRAW_INITIAL_MASKS:
        DrawDefinitionTaskRegion(state->first_mask_task,(s16)(308-state->edge_motion[0]),0,(s16)(-68-state->edge_motion[0]),248,0);
        DrawDefinitionTaskRegion(state->first_mask_task,(s16)(state->edge_motion[0]+308),0,(s16)(state->edge_motion[0]-68),248,1);
        ClearDefinitionTaskDrawingBuffer(state->second_mask_task);
        DrawDefinitionTaskCircle(state->second_mask_task,120,124,state->radius_motion[0]);
        AdvanceDefinitionRamp(state->edge_motion);
        AdvanceDefinitionRamp(state->radius_motion);
        if (++state->counter>5) {
            ReleaseOwnedEffectTask(state->auxiliary_task);
            state->auxiliary_task=0;
            state->jitter_child=CreateTaskInCurrentGroup(StepShortJitterDefinitionObject,28,&first,owner);
            first.argument=state->argument;
            state->offset_child=CreateTaskInCurrentGroup(StepFiveOffsetObjectMotion,16,&first,owner);
            first.argument=&state->first_mask_task;
            state->ellipse_child=CreateTaskInCurrentGroup(StepStaggeredEllipseWindowTransition,68,&first,owner);
            state->stage_task=CreateDefinitionStageTask(gPairedMaskStageSequence,1,4,0,owner);
            state->counter=0;
            event->phase++;
        }
        break;
    case MASK_OBJECT_TRANSITION_WAIT_CHILDREN:
        AdvanceDefinitionRamp(state->motion_28);
        AdvanceDefinitionRamp(state->radius_motion);
        if (state->counter<=7) state->counter++;
        else if (!(state->jitter_child=PollAndReleaseDefinitionChild(state->jitter_child)) &&
                 !(state->offset_child=PollAndReleaseDefinitionChild(state->offset_child)) &&
                 !(state->ellipse_child=PollAndReleaseDefinitionChild(state->ellipse_child))) {
            state->counter=1;
            event->phase++;
        }
        break;
    case MASK_OBJECT_TRANSITION_START_REMOVAL:
        if (--state->counter==0) {
            second.argument=state->argument;
            state->removal_child=CreateTaskInCurrentGroup(StepStaggeredDefinitionObjectRemoval,40,&second,owner);
            event->phase++;
        }
        break;
    case MASK_OBJECT_TRANSITION_WAIT_RELEASES:
        if (!(state->first_mask_task=PollAndReleaseDefinitionObjectTask(state->first_mask_task)) &&
            !(state->second_mask_task=PollAndReleaseDefinitionObjectTask(state->second_mask_task)) &&
            !(state->removal_child=PollAndReleaseDefinitionChild(state->removal_child))) event->phase=MASK_OBJECT_TRANSITION_COMPLETE;
        break;
    }
    return 0;
}
