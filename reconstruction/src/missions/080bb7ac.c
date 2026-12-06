#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080BB7AC.c; SHA256 c4a63dc87e31b2336199d604347dcec1096ce5cd1ac433fdd1da1cc1127ec047; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Complete target [0x080BB7AC, 0x080BBBB0): 1028 bytes, 451 instructions,
 * plus the 13-entry jump table at 0x080BB7D4 and three literal pools.
 * One step of the ranked-object sequence: the camera visits the source_actor and
 * then every entry, each entry gets an effect, and on the way out every
 * entry's weight is added to its unit's counter at +0xD6 (capped at 10).
 * State 12, which func_080BB5C4 stores when it fills the list with bit 7 of
 * the global flags set, adds the ranks at once and finishes.  Returns 0 once
 * the sequence has finished. */

enum WeightedActorPresentationPhase {
    WEIGHTED_PRESENTATION_BEGIN_WORKSPACE = 0,
    WEIGHTED_PRESENTATION_ALLOCATE_MOTIONS = 1,
    WEIGHTED_PRESENTATION_FOCUS_SOURCE = 2,
    WEIGHTED_PRESENTATION_WAIT_COORDINATES = 3,
    WEIGHTED_PRESENTATION_FOCUS_ENTRY = 4,
    WEIGHTED_PRESENTATION_SHOW_ENTRY_WEIGHT = 5,
    WEIGHTED_PRESENTATION_WAIT_ENTRY_DELAY = 6,
    WEIGHTED_PRESENTATION_WAIT_RECORDS = 7,
    WEIGHTED_PRESENTATION_CREATE_MOTION_SET = 8,
    WEIGHTED_PRESENTATION_WAIT_SOURCE_DELAY = 9,
    WEIGHTED_PRESENTATION_APPLY_AND_CLEANUP = 10,
    WEIGHTED_PRESENTATION_FINISH_AFTER_MOTIONS = 11,
    WEIGHTED_PRESENTATION_APPLY_IMMEDIATELY = 12,
};

enum WeightedActorPresentationConstant {
    WEIGHTED_PRESENTATION_ENTRY_COUNT = 13,
    WEIGHTED_PRESENTATION_MOTION_BYTES = 0x44,
    WEIGHTED_PRESENTATION_MOTIONS_PER_ENTRY = 6,
    WEIGHTED_PRESENTATION_ALLOCATION_BYTES = 0x14B8,
    WEIGHTED_PRESENTATION_RETURN_STATE_COUNT = 34,
    WEIGHTED_PRESENTATION_COUNTER_D6_MAX = 10
};

typedef struct WeightedPresentationUnitView {
    u8 unknown_00[0xD6];
    u16 counter_d6;
    u8 unknown_D8[0x20];
    u8 facing;
} WeightedPresentationUnitView;

typedef struct WeightedPresentationActorView {
    WeightedPresentationUnitView *unit;
    u32 unknown_04;
    s16 x, y, z;
    u8 unknown_0E[0x11];
    s8 direction;
} WeightedPresentationActorView;

typedef struct {
    WeightedPresentationActorView *node;
    u8 weight;
    u8 unknown_05[3];
} WeightedPresentationEntry;

typedef struct {
    u8 unknown_00[WEIGHTED_PRESENTATION_MOTION_BYTES];
} WeightedPresentationMotionRecord;

typedef struct WeightedActorPresentation {
    WeightedPresentationEntry entries[WEIGHTED_PRESENTATION_ENTRY_COUNT];
    WeightedPresentationMotionRecord *motion_records;
    u8 motion_count;
    u8 selected_entry;
    u8 entry_count;
    u8 unknown_6F;
    s16 timer;
    u8 unknown_72[2];
    WeightedPresentationActorView *source_actor;
    u16 phase;
    u16 return_depth;
    u16 return_states[WEIGHTED_PRESENTATION_RETURN_STATE_COUNT];
} WeightedActorPresentation;

typedef void (*BufferInitializer)(void *destination, u32 size);
typedef void (*BufferFiller)(void *destination, u32 size, u32 value);

extern BufferInitializer const gWeightedPresentationClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern BufferFiller const gWeightedPresentationFillCallbacks[] __asm__("data_0836D4C0");
extern u8 gWeightedPresentationFillTarget[] __asm__("data_03003B20");

extern void BeginBattleActionWorkspace(void) __asm__("func_080A9270");
extern void BattleWorkspaceHook(void) __asm__("func_080A9298");
extern void EndBattleActionWorkspace(void) __asm__("func_080A929C");
extern s32 HasPendingRecord(void) __asm__("func_080A9448");
extern void *AllocateGlobalPoolBytes(u32 size) __asm__("func_08022840");
extern void ReleaseGlobalPoolAllocation(void *allocation) __asm__("func_08022854");
extern void BeginBattleCoordinateTransition(s16 x, s16 y, s16 z) __asm__("func_08096F3C");
extern u32 PollBattleCoordinateTransition(void) __asm__("func_08096F7C");
extern s32 ChooseBattleDisplacementDirection(s8 dx, s8 dz) __asm__("func_0809D6BC");
extern void ApplyActorVisualOperation(WeightedPresentationActorView *node, u16 action, s8 direction,
                          u16 item) __asm__("func_0809836C");
extern void func_08141520(u16 sound);
extern void RegisterBattleWorkspaceEffectAtCoordinates(u16 mode, s16 x, s16 y, s16 z, u32 effect) __asm__("func_080A92E4");
extern void WriteGameFlag(u16 bit_index, u16 enabled) __asm__("func_080C9574");
/* Both return a u8 here, where src/080BB4F8.c and src/080BB424.c return u32
 * (the same callee bytes either way).  The ROM sums into 080BB4F8's result
 * register (adds r0, r0, r1 at 0x080BB964; a u32 result gives adds r1, r1,
 * r0 and a 1024-byte function) and narrows 080BB424's result before the
 * test (lsls r0, r0, #24 at 0x080BBB8A). */
extern u8 InitializeWeightedActorMotionRecord(WeightedPresentationActorView *source, WeightedPresentationActorView **destination,
                        WeightedPresentationMotionRecord *motion, s32 scalar) __asm__("func_080BB4F8");
extern u8 AdvanceAndDrawWeightedActorMotions(WeightedActorPresentation *state) __asm__("func_080BB424");

/* Saves the phase state on the return return_states. */
static inline void PushWeightedPresentationState(WeightedActorPresentation *state)
{
    state->return_states[state->return_depth++] = state->phase;
}

/* Resumes the state saved by the last PushWeightedPresentationState. */
static inline void PopWeightedPresentationState(WeightedActorPresentation *state)
{
    state->phase = state->return_states[--state->return_depth];
}

/* Adds every entry's weight to its unit's counter, capped at 10.  The ROM
 * expands this twice (0x080BBAFE and 0x080BBB48). */
static inline void ApplyWeightsToUnitCounterD6(WeightedActorPresentation *state)
{
    s32 i;

    WriteGameFlag(0x43, 1);
    for (i = 0; i < state->entry_count; i++) {
        s32 value = state->entries[i].node->unit->counter_d6 +
                    state->entries[i].weight;

        if (value > WEIGHTED_PRESENTATION_COUNTER_D6_MAX)
            value = WEIGHTED_PRESENTATION_COUNTER_D6_MAX;
        state->entries[i].node->unit->counter_d6 = value;
    }
}

s32 StepWeightedActorPresentation(WeightedActorPresentation *state) __asm__("func_080BB7AC");
s32 StepWeightedActorPresentation(WeightedActorPresentation *state)
{
    WeightedPresentationEntry *entry;
    WeightedPresentationActorView *node;
    s32 i;
    s32 j;

    switch (state->phase) {
    case WEIGHTED_PRESENTATION_BEGIN_WORKSPACE:
        BeginBattleActionWorkspace();
        state->phase = WEIGHTED_PRESENTATION_ALLOCATE_MOTIONS;
        break;
    case WEIGHTED_PRESENTATION_ALLOCATE_MOTIONS:
        BattleWorkspaceHook();
        /* 13 entries of 6 motion_records each. */
        state->motion_records = AllocateGlobalPoolBytes(WEIGHTED_PRESENTATION_ALLOCATION_BYTES);
        gWeightedPresentationClearCallbacks[0](state->motion_records, WEIGHTED_PRESENTATION_ALLOCATION_BYTES);
        state->phase = WEIGHTED_PRESENTATION_FOCUS_SOURCE;
        break;
    case WEIGHTED_PRESENTATION_FOCUS_ENTRY:
        BeginBattleCoordinateTransition(state->entries[state->selected_entry].node->x,
                      state->entries[state->selected_entry].node->y,
                      state->entries[state->selected_entry].node->z);
        state->phase = WEIGHTED_PRESENTATION_WAIT_COORDINATES;
        break;
    case WEIGHTED_PRESENTATION_FOCUS_SOURCE:
        BeginBattleCoordinateTransition(state->source_actor->x, state->source_actor->y, state->source_actor->z);
        state->phase = WEIGHTED_PRESENTATION_CREATE_MOTION_SET;
        PushWeightedPresentationState(state);
        state->phase = WEIGHTED_PRESENTATION_WAIT_COORDINATES;
        break;
    case WEIGHTED_PRESENTATION_WAIT_COORDINATES:
        if (!PollBattleCoordinateTransition())
            PopWeightedPresentationState(state);
        break;
    case WEIGHTED_PRESENTATION_CREATE_MOTION_SET: {
        WeightedPresentationActorView *source_actor = state->source_actor;
        WeightedPresentationActorView *target = state->entries[0].node;

        ApplyActorVisualOperation(source_actor, 6,
                      ChooseBattleDisplacementDirection((target->x >> 5) - (source_actor->x >> 5),
                                    (target->z >> 5) - (source_actor->z >> 5)),
                      0);
        g_control_flags_03000940.bldcnt_lo = 0x40;
        g_control_flags_03000940.bldcnt_hi = 0x3F;
        g_control_flags_03000940.bldalpha_lo = 10;
        g_control_flags_03000940.bldalpha_hi = 16;
        gWeightedPresentationFillCallbacks[0](gWeightedPresentationFillTarget, 0x20, 0xFF);
        for (i = 0; i < state->entry_count; i++) {
            for (j = 0; j < WEIGHTED_PRESENTATION_MOTIONS_PER_ENTRY; j++)
                state->motion_count += InitializeWeightedActorMotionRecord(
                    state->source_actor, &state->entries[i].node,
                    &state->motion_records[state->motion_count], j * 42);
        }
        state->timer = 0;
        state->phase = WEIGHTED_PRESENTATION_SHOW_ENTRY_WEIGHT;
        PushWeightedPresentationState(state);
        state->phase = WEIGHTED_PRESENTATION_FOCUS_ENTRY;
        PushWeightedPresentationState(state);
        state->phase = WEIGHTED_PRESENTATION_WAIT_SOURCE_DELAY;
        func_08141520(0x98);
        break;
    }
    case WEIGHTED_PRESENTATION_WAIT_SOURCE_DELAY:
        if (++state->timer > 47) {
            ApplyActorVisualOperation(state->source_actor, 0, state->source_actor->direction, 0);
            state->source_actor->unit->facing = state->source_actor->direction;
            PopWeightedPresentationState(state);
        }
        break;
    case WEIGHTED_PRESENTATION_SHOW_ENTRY_WEIGHT:
        entry = &state->entries[state->selected_entry];
        node = entry->node;
        RegisterBattleWorkspaceEffectAtCoordinates(0, node->x, node->y + 48, node->z,
                      (entry->weight == 1 ? 0x1A : 0x1B));
        state->timer = 0;
        state->phase = WEIGHTED_PRESENTATION_WAIT_ENTRY_DELAY;
        break;
    case WEIGHTED_PRESENTATION_WAIT_ENTRY_DELAY:
        if (++state->timer > 89) {
            func_08141520(0x1F6);
            if (++state->selected_entry >= state->entry_count) {
                state->phase = WEIGHTED_PRESENTATION_APPLY_AND_CLEANUP;
                PushWeightedPresentationState(state);
                state->phase = WEIGHTED_PRESENTATION_WAIT_RECORDS;
            } else {
                state->phase = WEIGHTED_PRESENTATION_SHOW_ENTRY_WEIGHT;
                PushWeightedPresentationState(state);
                state->phase = WEIGHTED_PRESENTATION_FOCUS_ENTRY;
            }
        }
        break;
    case WEIGHTED_PRESENTATION_WAIT_RECORDS:
        if (!HasPendingRecord())
            PopWeightedPresentationState(state);
        break;
    case WEIGHTED_PRESENTATION_APPLY_AND_CLEANUP:
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.bldcnt_hi = 0;
        EndBattleActionWorkspace();
        ReleaseGlobalPoolAllocation(state->motion_records);
        state->motion_count = 0;
        ApplyWeightsToUnitCounterD6(state);
        state->phase = WEIGHTED_PRESENTATION_FINISH_AFTER_MOTIONS;
        break;
    case WEIGHTED_PRESENTATION_APPLY_IMMEDIATELY:
        ApplyWeightsToUnitCounterD6(state);
        return 0;
    }
    if (!AdvanceAndDrawWeightedActorMotions(state) && state->phase == WEIGHTED_PRESENTATION_FINISH_AFTER_MOTIONS)
        return 0;
    return 1;
}
