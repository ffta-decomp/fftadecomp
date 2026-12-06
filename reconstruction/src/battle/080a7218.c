#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080A7218.c; SHA256 4c35a54424bc3a04d6074f6707fd94df8fe55da93222b71d72b1f292dbc3b0d2; original notices retained. */

/* Complete [0x080A7218, 0x080A75BC): 932 bytes, including the thirteen-entry
 * jump table at 0x080A72A4 and the literal pools.  Steps the result built by
 * func_080A7138 (src/080A7138.c). */
enum UnitProgressPresentationCapacity {
    PROGRESS_REFERENCE_COUNT = 13,
    PROGRESS_RETURN_STATE_COUNT = (0x8C - 0x48) / 2
};

enum UnitProgressPresentationState {
    PROGRESS_BEGIN_WORKSPACE = 0,
    PROGRESS_PREPARE_ENTRY = 1,
    PROGRESS_FOCUS_ENTRY = 2,
    PROGRESS_PRESENT_INCREMENT = 3,
    PROGRESS_FIND_ADVANCED_REFERENCE = 4,
    PROGRESS_NEXT_ENTRY = 5,
    PROGRESS_FOCUS_ADVANCED_REFERENCE = 6,
    PROGRESS_WAIT_COORDINATE_TRANSITION = 7,
    PROGRESS_PRESENT_ADVANCE = 8,
    PROGRESS_WAIT_ACTOR_HANDLES = 9,
    PROGRESS_WAIT_ADVANCE_PHASE = 10,
    PROGRESS_WAIT_DELAY = 11,
    PROGRESS_FINISH_WORKSPACE = 12,
};

enum UnitProgressPresentationPhase {
    PROGRESS_PHASE_IDLE = 0,
    PROGRESS_PHASE_HOLD = 1,
    PROGRESS_PHASE_WAIT_RECORD = 2,
};

typedef struct ProgressUnit ProgressUnit;

typedef struct {
    ProgressUnit *unit;
    u8 unknown_04[4];
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_0E[0x11];
    s8 direction;
} ProgressUnitReference;

typedef struct {
    ProgressUnitReference *reference;
    u16 increment;
    u16 unknown_06;
} UnitProgressEntry;

/* The 0x8C-byte result of func_080A7138. */
typedef struct {
    ProgressUnitReference *advanced_references[PROGRESS_REFERENCE_COUNT];
    u16 advanced_count;
    u16 advanced_index;
    u16 delay;
    u8 unknown_3A[2];
    UnitProgressEntry *entries;
    u8 entry_index;
    u8 processed_count;
    u8 timer;
    u8 phase;
    u16 state;
    u16 return_depth;
    u16 return_states[PROGRESS_RETURN_STATE_COUNT];
} UnitProgressPresentation;

typedef struct {
    u8 unknown_00[0x16];
    u16 filtered_pressed;
} ProgressPresentationInput;

extern u8 g_state_02000000[];
extern ProgressPresentationInput g_state_0200F390;

extern s32 ServiceManagedRecordResult(void) __asm__("func_08025464");
extern void SetManagedRecordHalfwords(void) __asm__("func_08029514");
extern void BeginBattleActionWorkspace(void) __asm__("func_080A9270");
extern void BattleWorkspaceHook(void) __asm__("func_080A9298");
extern void EndBattleActionWorkspace(void) __asm__("func_080A929C");
extern s32 HasPendingRecord(void) __asm__("func_080A9448");
extern void func_08025688(u16 identifier, u16 value, const void *argument);
extern s32 func_080C7EA4(const void *object, u32 selector);
extern void BeginBattleCoordinateTransition(s16 x, s16 y, s16 z) __asm__("func_08096F3C");
extern u32 PollBattleCoordinateTransition(void) __asm__("func_08096F7C");
extern void func_080A92E4(u16 mode, s16 x, s16 y, s16 z, u32 effect);
extern void func_08141780(float volume);
extern void func_08141570(s32 player_id, u16 song_id);
/* The call sign-extends both bytes (0x080A748C-0x080A7494), as the other
 * callers' s8 declarations do; the definition (src/0812F0E4.c) has u8. */
extern u8 func_0812F0E4(const ProgressUnit *unit, s8 x, s8 z);
extern u8 func_080CD6A8(const void *object);
extern void ApplyAutomaticBattleActorVisual(ProgressUnitReference *object, u16 value, s8 increment) __asm__("func_0809A298");
extern u32 PollBattleRecordHandles(const void *owner) __asm__("func_08099C64");
extern void func_0809836C(void *object, u16 action, s8 value, u16 option);

u8 StepUnitProgressPresentation(UnitProgressPresentation *result) __asm__("func_080A7218");
u8 StepUnitProgressPresentation(UnitProgressPresentation *result)
{
    switch (result->phase) {
    case PROGRESS_PHASE_HOLD:
        ServiceManagedRecordResult();
        if (++result->timer > 15 && (g_state_0200F390.filtered_pressed & 3))
            result->timer = 120;
        if (result->timer >= 120) {
            result->timer = 0;
            SetManagedRecordHalfwords();
            result->phase = PROGRESS_PHASE_WAIT_RECORD;
        }
        break;
    case PROGRESS_PHASE_WAIT_RECORD:
        if ((u16)ServiceManagedRecordResult()) {
            result->phase = PROGRESS_PHASE_IDLE;
            result->timer = 0;
        }
        break;
    }

    switch (result->state) {
    case PROGRESS_BEGIN_WORKSPACE:
        BeginBattleActionWorkspace();
        result->state = PROGRESS_PREPARE_ENTRY;
        break;
    case PROGRESS_PREPARE_ENTRY:
        BattleWorkspaceHook();
        result->state = PROGRESS_PRESENT_INCREMENT;
        if (!(g_state_02000000[0x2FC1] & 1)) {
            result->return_states[result->return_depth++] = result->state;
            result->state = PROGRESS_FOCUS_ENTRY;
        }
        break;
    case PROGRESS_PRESENT_INCREMENT:
        if (!(g_state_02000000[0x2FC1] & 1)) {
            func_08025688(0x14, result->entries[result->entry_index].increment, 0);
            result->phase = PROGRESS_PHASE_HOLD;
            result->timer = 0;
        }
        result->state = PROGRESS_FIND_ADVANCED_REFERENCE;
        break;
    case PROGRESS_FIND_ADVANCED_REFERENCE:
        if (result->phase != PROGRESS_PHASE_IDLE)
            break;
        for (result->advanced_index = 0; result->advanced_index < result->advanced_count;
             result->advanced_index++) {
            if (result->advanced_references[result->advanced_index] ==
                result->entries[result->entry_index].reference) {
                result->state = PROGRESS_PRESENT_ADVANCE;
                result->return_states[result->return_depth++] = result->state;
                result->state = PROGRESS_FOCUS_ADVANCED_REFERENCE;
                return 1;
            }
        }
        /* fall through */
    case PROGRESS_NEXT_ENTRY:
        if (++result->entry_index >= result->processed_count) {
            result->state = PROGRESS_FINISH_WORKSPACE;
        } else {
            result->state = PROGRESS_PRESENT_INCREMENT;
            if (!(g_state_02000000[0x2FC1] & 1)) {
                result->return_states[result->return_depth++] = result->state;
                result->state = PROGRESS_FOCUS_ENTRY;
            }
        }
        break;
    case PROGRESS_FOCUS_ENTRY:
        BeginBattleCoordinateTransition(result->entries[result->entry_index].reference->x,
                      result->entries[result->entry_index].reference->y,
                      result->entries[result->entry_index].reference->z);
        result->state = PROGRESS_WAIT_COORDINATE_TRANSITION;
        break;
    case PROGRESS_FOCUS_ADVANCED_REFERENCE:
        BeginBattleCoordinateTransition(result->advanced_references[result->advanced_index]->x,
                      result->advanced_references[result->advanced_index]->y,
                      result->advanced_references[result->advanced_index]->z);
        result->state = PROGRESS_WAIT_COORDINATE_TRANSITION;
        break;
    case PROGRESS_WAIT_COORDINATE_TRANSITION:
        if (!PollBattleCoordinateTransition())
            result->state = result->return_states[--result->return_depth];
        break;
    case PROGRESS_PRESENT_ADVANCE:
        if (result->phase != PROGRESS_PHASE_IDLE)
            break;
        if (!(g_state_02000000[0x2FC1] & 1)) {
            func_08025688(0x15, 0,
                          (const void *)func_080C7EA4(
                              result->advanced_references[result->advanced_index]->unit, 0));
            result->phase = PROGRESS_PHASE_HOLD;
        }
        result->timer = 0;
        result->state = PROGRESS_WAIT_ADVANCE_PHASE;
        func_080A92E4(0, result->advanced_references[result->advanced_index]->x,
                      result->advanced_references[result->advanced_index]->y + 0x30,
                      result->advanced_references[result->advanced_index]->z, 0x17);
        func_08141780(0.5f);
        func_08141570(1, 8);
        if (!func_0812F0E4(result->advanced_references[result->advanced_index]->unit,
                           result->advanced_references[result->advanced_index]->x >> 5,
                           result->advanced_references[result->advanced_index]->z >> 5) ||
            func_080CD6A8(result->advanced_references[result->advanced_index]->unit)) {
            result->delay = 0x40;
            result->return_states[result->return_depth++] = result->state;
            result->state = PROGRESS_WAIT_DELAY;
        } else {
            ApplyAutomaticBattleActorVisual(result->advanced_references[result->advanced_index], 0x18,
                          result->advanced_references[result->advanced_index]->direction);
            result->return_states[result->return_depth++] = result->state;
            result->state = PROGRESS_WAIT_ACTOR_HANDLES;
        }
        break;
    case PROGRESS_WAIT_ACTOR_HANDLES:
        if (!PollBattleRecordHandles(result->advanced_references[result->advanced_index]))
            break;
        /* fall through */
    case PROGRESS_WAIT_DELAY:
        if (result->state == PROGRESS_WAIT_DELAY && result->delay != 0) {
            result->delay--;
            break;
        }
        if (result->phase != PROGRESS_PHASE_IDLE)
            break;
        if (HasPendingRecord() != 0)
            break;
        func_08141780(1.0f);
        func_0809836C(result->advanced_references[result->advanced_index], 0,
                      result->advanced_references[result->advanced_index]->direction, 0);
        result->state = result->return_states[--result->return_depth];
        break;
    case PROGRESS_WAIT_ADVANCE_PHASE:
        if (result->phase == PROGRESS_PHASE_IDLE)
            result->state = PROGRESS_NEXT_ENTRY;
        break;
    case PROGRESS_FINISH_WORKSPACE:
        EndBattleActionWorkspace();
        return 0;
    }
    return 1;
}
