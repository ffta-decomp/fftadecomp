#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Source reuse: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, src/080ACC24.c; original notices retained, no additional license grant. */

/* Complete [0x080ACC24, 0x080AD166): 1346 bytes, including middle literals. */

enum RepeatedActorImpactPhase {
    IMPACT_SEQUENCE_INITIALIZE = 0,
    IMPACT_SEQUENCE_REPEAT = 1,
    IMPACT_SEQUENCE_FINISH_MOTION = 2,
};

enum RepeatedActorImpactFlag { IMPACT_TRANSITION_PENDING = 0x10 };

typedef struct {
    u8 unknown_00[8];
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_0E[0x11];
    s8 direction;
    u8 unknown_20[0x10];
    u32 flags;
} ImpactSequenceActorView;

typedef struct {
    s32 velocity_q8;
    s32 height_q8;
    s32 landing_height_q8;
} ImpactSequenceVerticalMotion;

typedef struct {
    u16 first;
    u16 second;
    u16 third;
    u8 level;
} ImpactSequenceTransitionParameters;

typedef struct {
    ImpactSequenceActorView *actor;
    ImpactSequenceVerticalMotion actor_motion;
    ImpactSequenceVerticalMotion target_motion;
    u8 unknown_1C[0x1A];
    u16 visual_option;
    u8 unknown_38[6];
    s8 direction;
    /* Impact count in phase 1; saved target-moving flag in phase 2. */
    s8 counter;
    u8 flags;
    u8 unknown_41[0xB3];
    s16 effect_x;
    s16 effect_y;
    s16 effect_z;
    u8 unknown_FA[2];
    u8 effect_parameter_a;
    u8 effect_parameter_b;
    u8 unknown_FE[2];
    ImpactSequenceTransitionParameters transition;
    u8 unknown_108[0x2A];
    s8 step_x;
    s8 step_z;
    u8 unknown_134[2];
    s16 destination_x;
    s16 destination_z;
    u16 unknown_13A;
    u16 phase;
} RepeatedActorImpactState;

extern u8 PollTaskStateByte(const void *task) __asm__("func_080D3878");
extern void ConfigureImpactTaskTransition(void *task, const ImpactSequenceTransitionParameters *parameters) __asm__("func_080E2848");
extern void ReadBattleDirectionStep(s8 direction, s8 *x, s8 *z) __asm__("func_0809D66C");
extern void ApplyActorVisualOperation(ImpactSequenceActorView *actor, u16 visual_option, s8 direction, u16 command) __asm__("func_0809836C");
extern u8 AdvanceActorPlanarPositionTowardDestination(RepeatedActorImpactState *state, s32 distance) __asm__("func_080A9E6C");
extern s32 ReadPreferredActorHandleValue(ImpactSequenceActorView *actor) __asm__("func_08099C34");
extern void UpdateBattlePendingHandleFlags(ImpactSequenceActorView *actor, u32 clear, u32 set) __asm__("func_0809A570");
extern void CompareBattleDirectionPair(s8 first, s8 second, s8 *first_direction_flag, s8 *second_direction_flag) __asm__("func_080A8390");
extern u32 NextRandom15(void) __asm__("func_08002804");
extern s32 SignedModulo(s32 dividend, s32 divisor) __asm__("func_08142950");
extern void AdmitProjectedBattleEffect(void *effect, s16 x, s16 y, s16 z, u8 argument, u8 status) __asm__("func_080E2C00");
extern void func_08141520(u16 sound);
extern s32 ReadContentUnitCoordinateValue(ImpactSequenceActorView *actor, s8 x, s8 z) __asm__("func_08099C1C");
extern u32 PollBattleRecordHandles(const ImpactSequenceActorView *actor) __asm__("func_08099C64");

u32 StepRepeatedActorImpactSequence(RepeatedActorImpactState *state, ImpactSequenceActorView *target, void *task, void *effect) __asm__("func_080ACC24");
u32 StepRepeatedActorImpactSequence(RepeatedActorImpactState *state, ImpactSequenceActorView *target, void *task, void *effect)
{
    s8 first_direction_flag;
    s8 second_direction_flag;

    if ((state->flags & IMPACT_TRANSITION_PENDING) && PollTaskStateByte(task)) {
        state->transition.first = 2;
        state->transition.second = 2;
        state->transition.third = 2;
        state->transition.level = 8;
        ConfigureImpactTaskTransition(task, &state->transition);
        state->flags &= ~IMPACT_TRANSITION_PENDING;
    }

    switch (state->phase) {
    case IMPACT_SEQUENCE_INITIALIZE:
        state->flags |= 2;
        state->actor->flags &= ~1;
        ReadBattleDirectionStep(state->direction, &state->step_x, &state->step_z);
        state->actor->x = (((target->x >> 5) - state->step_x) << 5) + 16;
        state->actor->z = (((target->z >> 5) - state->step_z) << 5) + 16;
        state->destination_x = (((target->x >> 5) - state->step_x * 3) << 5) + 16;
        state->destination_z = (((target->z >> 5) - state->step_z * 3) << 5) + 16;
        /* src/080AB358.c's text: the ROM sign-extends each step before
         * negating it (ldrsb at 0x080ACD3C and 0x080ACD44). */
        state->step_x *= -1;
        state->step_z *= -1;
        state->actor_motion.landing_height_q8 = target->y << 8;
        state->actor_motion.height_q8 = (target->y - 0x30) << 8;
        state->actor_motion.velocity_q8 = 0x600;
        state->actor->y = state->actor_motion.height_q8 >> 8;
        state->target_motion.landing_height_q8 = target->y << 8;
        state->target_motion.height_q8 = target->y << 8;
        state->target_motion.velocity_q8 = 0;
        ApplyActorVisualOperation(state->actor, 7, state->direction, state->visual_option);
        state->counter = 8;
        state->phase = IMPACT_SEQUENCE_REPEAT;
        break;
    case IMPACT_SEQUENCE_REPEAT: {
        ImpactSequenceVerticalMotion *motion;

        motion = &state->target_motion;
        motion->height_q8 += motion->velocity_q8;
        motion->velocity_q8 -= 0x99;
        if (motion->landing_height_q8 >= motion->height_q8 && motion->velocity_q8 <= 0)
            motion->height_q8 = motion->landing_height_q8;
        target->y = state->target_motion.height_q8 >> 8;
        AdvanceActorPlanarPositionTowardDestination(state, 4);
        if (ReadPreferredActorHandleValue(state->actor) == 0) {
            func_08141520(0x80);
            ApplyActorVisualOperation(target, 5, target->direction, 0);
            UpdateBattlePendingHandleFlags(target, 0, 0x8000);
            CompareBattleDirectionPair(state->actor->direction, target->direction, &first_direction_flag, &second_direction_flag);
            if (first_direction_flag != 0)
                UpdateBattlePendingHandleFlags(target, 0, 0x200);
            if (second_direction_flag != 0)
                UpdateBattlePendingHandleFlags(target, 0, 0x400);
            state->effect_x = target->x + SignedModulo((s16)NextRandom15(), 33) - 16;
            state->effect_y = target->y + SignedModulo((s16)NextRandom15(), 33);
            state->effect_z = target->z + SignedModulo((s16)NextRandom15(), 33) - 16;
            state->effect_parameter_a = 1;
            state->effect_parameter_b = 0;
            AdmitProjectedBattleEffect(effect, state->effect_x, state->effect_y, state->effect_z,
                          state->effect_parameter_a, state->effect_parameter_b);
            state->effect_x = state->actor->x;
            state->effect_y = state->actor->y;
            state->effect_z = state->actor->z;
            state->effect_parameter_a = 2;
            state->effect_parameter_b = 3;
            AdmitProjectedBattleEffect(effect, state->effect_x, state->effect_y, state->effect_z,
                          state->effect_parameter_a, state->effect_parameter_b);
            state->destination_x += state->step_x * 8;
            state->destination_z += state->step_z * 8;
            state->target_motion.landing_height_q8 =
                ReadContentUnitCoordinateValue(target, target->x >> 5, target->z >> 5) << 12;
            state->counter--;
            state->flags |= IMPACT_TRANSITION_PENDING;
            /* The first hit tests the count before this decrement,
             * count + 1, as src/080ABBD8.c tests its count; the ROM reads
             * count afresh for the second test (0x080ACF88) instead of
             * reusing the value compared at 0x080ACF68. */
            if (state->counter + 1 == 8) {
                state->target_motion.velocity_q8 = 0xA19;
                ApplyActorVisualOperation(state->actor, 7, state->direction, state->visual_option);
            } else if (state->counter != 0) {
                state->flags &= ~2;
                ApplyActorVisualOperation(state->actor, 7, state->direction, state->visual_option);
                UpdateBattlePendingHandleFlags(state->actor, 0, 0x2000);
                state->target_motion.velocity_q8 = 0x500;
            }
        }
        motion = &state->actor_motion;
        motion->height_q8 += motion->velocity_q8;
        motion->velocity_q8 -= 0x99;
        if (motion->landing_height_q8 >= motion->height_q8 && motion->velocity_q8 <= 0)
            motion->height_q8 = motion->landing_height_q8;
        state->actor->y = state->actor_motion.height_q8 >> 8;
        if (PollBattleRecordHandles(state->actor)) {
            ApplyActorVisualOperation(state->actor, 3, state->direction, 0);
            state->actor_motion.landing_height_q8 = (state->actor->y - 0x30) << 8;
            state->actor_motion.height_q8 = state->actor->y << 8;
            state->actor_motion.velocity_q8 = 0x800;
            state->actor->y = state->actor_motion.height_q8 >> 8;
            state->counter = 1;
            state->phase = IMPACT_SEQUENCE_FINISH_MOTION;
        }
        break;
    }
    case IMPACT_SEQUENCE_FINISH_MOTION: {
        ImpactSequenceVerticalMotion *motion;
        s32 moving;
        s32 target_moving;

        if (state->step_x)
            state->actor->x += state->step_x * 4;
        if (state->step_z)
            state->actor->z += state->step_z * 4;
        motion = &state->actor_motion;
        motion->height_q8 += motion->velocity_q8;
        motion->velocity_q8 -= 0x99;
        if (motion->landing_height_q8 >= motion->height_q8 && motion->velocity_q8 <= 0) {
            motion->height_q8 = motion->landing_height_q8;
            moving = 0;
        } else {
            moving = 1;
        }
        state->actor->y = state->actor_motion.height_q8 >> 8;
        motion = &state->target_motion;
        motion->height_q8 += motion->velocity_q8;
        motion->velocity_q8 -= 0x99;
        if (motion->landing_height_q8 >= motion->height_q8 && motion->velocity_q8 <= 0) {
            motion->height_q8 = motion->landing_height_q8;
            target_moving = 0;
        } else {
            target_moving = 1;
        }
        if (target_moving != state->counter) {
            ApplyActorVisualOperation(target, 5, target->direction, 0);
            state->effect_x = target->x;
            state->effect_y = target->y;
            state->effect_z = target->z;
            state->effect_parameter_a = 2;
            state->effect_parameter_b = 0;
            AdmitProjectedBattleEffect(effect, state->effect_x, state->effect_y, state->effect_z,
                          state->effect_parameter_a, state->effect_parameter_b);
            func_08141520(0x89);
            state->counter = target_moving;
        }
        target->y = state->target_motion.height_q8 >> 8;
        if (!moving) {
            state->actor->flags |= 1;
            if (!target_moving) {
                state->flags = 0;
                return 0;
            }
        }
        break;
    }
    }
    return 1;
}
