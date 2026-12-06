#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080AD168.c; SHA256 6c294061dc62ca2a205b5a488d11cb571ba824a1d614aa0d4d7bd766f538c14a; original notices retained. */

/* Complete [0x080AD168, 0x080AD66C): 1284 bytes, including middle literals. */

enum DirectionOffsetImpactPhase {
    DIRECTIONAL_IMPACT_INITIALIZE = 0,
    DIRECTIONAL_IMPACT_STRIKE_SEQUENCE = 1,
    DIRECTIONAL_IMPACT_LOWER_TARGET = 2,
    DIRECTIONAL_IMPACT_WAIT_GLOBAL_COORDINATES = 3,
};

enum DirectionOffsetImpactFlag { DIRECTIONAL_IMPACT_TRANSITION_PENDING = 0x10 };

typedef struct {
    u8 unknown_00[8];
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_0E[0x11];
    s8 direction;
    u8 unknown_20[0x10];
    u32 flags;
} DirectionalImpactActorView;

typedef struct {
    s32 velocity_q8;
    s32 height_q8;
    s32 landing_height_q8;
} DirectionalImpactVerticalMotion;

typedef struct {
    u16 first;
    u16 second;
    u16 third;
    u8 level;
} DirectionalImpactTransitionParameters;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 unknown_06;
} DirectionalImpactPosition;

typedef struct {
    DirectionalImpactActorView *actor;
    /* Actor arc in phase 1; target descent in phase 2. */
    DirectionalImpactVerticalMotion motion;
    u8 unknown_10[0x26];
    u16 item_ids[2];
    u16 unknown_3A;
    u8 unknown_3C;
    u8 item_count;
    s8 direction;
    s8 impact_index;
    u8 flags;
    u8 unknown_41[0xB3];
    s16 effect_x;
    s16 effect_y;
    s16 effect_z;
    u8 unknown_FA[2];
    u8 effect_parameter_a;
    u8 effect_parameter_b;
    u8 unknown_FE[2];
    DirectionalImpactTransitionParameters transition;
    u8 unknown_108[0x2A];
    s8 step_x;
    s8 step_z;
    u8 unknown_134[2];
    s16 destination_x;
    s16 destination_z;
    u16 unknown_13A;
    u16 phase;
} DirectionOffsetImpactState;

/* Direction offsets for the four hits.  Four bytes: the next table, at
 * 0x0839457D, has its own literal word at 0x080AE8E8. */
extern const s8 gDirectionalImpactOffsets[4] __asm__("data_08394579");

extern u8 PollTaskStateByte(const void *task) __asm__("func_080D3878");
extern void ConfigureImpactTaskTransition(void *task, const DirectionalImpactTransitionParameters *parameters) __asm__("func_080E2848");
extern void WriteBattleDirectionStep(s8 direction, s8 *x, s8 *z) __asm__("func_0809D66C");
extern void ApplyActorVisualOperation(DirectionalImpactActorView *actor, u16 animation, s8 direction, u16 command) __asm__("func_0809836C");
extern u8 AdvanceActorPlanarPositionTowardDestination(DirectionOffsetImpactState *state, s32 distance) __asm__("func_080A9E6C");
extern s32 ReadPreferredActorHandleValue(DirectionalImpactActorView *actor) __asm__("func_08099C34");
extern void UpdateBattlePendingHandleFlags(DirectionalImpactActorView *actor, u32 clear, u32 set) __asm__("func_0809A570");
extern void CompareBattleDirectionPair(s8 first, s8 second, s8 *first_direction_flag, s8 *second_direction_flag) __asm__("func_080A8390");
extern u32 NextRandom15(void) __asm__("func_08002804");
extern s32 SignedModulo(s32 dividend, s32 divisor) __asm__("func_08142950");
extern void AdmitProjectedBattleEffect(void *effect, s16 x, s16 y, s16 z, u8 argument, u8 status) __asm__("func_080E2C00");
extern void func_08141520(u16 sound);
extern s32 ReadContentUnitCoordinateValue(DirectionalImpactActorView *actor, s8 x, s8 z) __asm__("func_08099C1C");
extern u32 ConfigureAndAdvanceGlobalCoordinates(const DirectionalImpactPosition *source, u32 value_08, u32 value_0E,
                         u32 value_0A, u32 value_0C) __asm__("func_080A83A4");
extern void PlayItemCategoryCue(u16 command) __asm__("func_080A7EC4");
extern u32 AdvanceGlobalCoordinateRecord(void) __asm__("func_080A83DC");
extern u32 PollBattleRecordHandles(const DirectionalImpactActorView *actor) __asm__("func_08099C64");

u32 StepDirectionOffsetActorImpactSequence(DirectionOffsetImpactState *state, DirectionalImpactActorView *target, void *task, void *effect) __asm__("func_080AD168");
u32 StepDirectionOffsetActorImpactSequence(DirectionOffsetImpactState *state, DirectionalImpactActorView *target, void *task, void *effect)
{
    s8 first_direction_flag;
    s8 second_direction_flag;
    DirectionalImpactPosition position;

    if ((state->flags & DIRECTIONAL_IMPACT_TRANSITION_PENDING) && PollTaskStateByte(task)) {
        state->transition.first = 2;
        state->transition.second = 2;
        state->transition.third = 2;
        state->transition.level = 6;
        ConfigureImpactTaskTransition(task, &state->transition);
        state->flags &= ~DIRECTIONAL_IMPACT_TRANSITION_PENDING;
    }

    switch (state->phase) {
    case DIRECTIONAL_IMPACT_INITIALIZE:
        if (state->item_count < 2)
            state->item_ids[1] = state->item_ids[0];
        state->flags |= 2;
        state->actor->flags &= ~1;
        WriteBattleDirectionStep(state->direction, &state->step_x, &state->step_z);
        state->actor->x = (((target->x >> 5) - state->step_x * 4) << 5) + 16;
        state->actor->z = (((target->z >> 5) - state->step_z * 4) << 5) + 16;
        state->destination_x = (((target->x >> 5) - state->step_x) << 5) + 16;
        state->destination_z = (((target->z >> 5) - state->step_z) << 5) + 16;
        state->motion.landing_height_q8 = target->y << 8;
        state->motion.height_q8 = (target->y - 48) << 8;
        state->motion.velocity_q8 = 0x900;
        state->actor->y = state->motion.height_q8 >> 8;
        ApplyActorVisualOperation(state->actor, 7, state->direction, state->item_ids[0]);
        state->phase = DIRECTIONAL_IMPACT_STRIKE_SEQUENCE;
        break;
    case DIRECTIONAL_IMPACT_STRIKE_SEQUENCE: {
        DirectionalImpactVerticalMotion *motion;
        s32 height_offset;
        s32 direction;

        motion = &state->motion;
        motion->height_q8 += motion->velocity_q8;
        motion->velocity_q8 -= 0x99;
        if (motion->landing_height_q8 >= motion->height_q8 && motion->velocity_q8 <= 0)
            motion->height_q8 = motion->landing_height_q8;
        state->actor->y = state->motion.height_q8 >> 8;
        AdvanceActorPlanarPositionTowardDestination(state, 4);
        if (ReadPreferredActorHandleValue(state->actor) != 0)
            break;
        state->flags &= ~2;
        ApplyActorVisualOperation(target, 5, target->direction, 0);
        UpdateBattlePendingHandleFlags(target, 0, 0x8000);
        CompareBattleDirectionPair(state->actor->direction, target->direction, &first_direction_flag, &second_direction_flag);
        if (first_direction_flag != 0)
            UpdateBattlePendingHandleFlags(target, 0, 0x200);
        if (second_direction_flag != 0)
            UpdateBattlePendingHandleFlags(target, 0, 0x400);
        state->impact_index++;
        state->effect_x = target->x - state->step_x * 16;
        /* The ROM adds 8 to the remainder (0x080AD3A4) before it adds
         * target->y (0x080AD3A6-0x080AD3A8), the step src/080A9F24.c and
         * src/080ABBD8.c spell this way. */
        height_offset = SignedModulo((s16)NextRandom15(), 9) + 8;
        state->effect_y = target->y + height_offset;
        state->effect_z = target->z - state->step_z * 16;
        state->effect_parameter_a = 1;
        state->effect_parameter_b = 0;
        AdmitProjectedBattleEffect(effect, state->effect_x, state->effect_y, state->effect_z,
                      state->effect_parameter_a, state->effect_parameter_b);
        if (state->impact_index >= sizeof(gDirectionalImpactOffsets)) {
            func_08141520(0x8B);
            /* The ROM clears 2 a second time (0x080AD40A; first 0x080AD30C). */
            state->flags &= ~2;
            state->motion.landing_height_q8 =
                ReadContentUnitCoordinateValue(target, target->x >> 5, target->z >> 5) << 12;
            state->motion.height_q8 = target->y << 8;
            state->motion.velocity_q8 = -0x800;
            /* The ROM calls ReadContentUnitCoordinateValue again here (0x080AD440). */
            position.y = ReadContentUnitCoordinateValue(target, target->x >> 5, target->z >> 5) << 4;
            position.x = target->x;
            position.z = target->z;
            ConfigureAndAdvanceGlobalCoordinates(&position, 8, 1, -0x78, -0x56);
            state->phase = DIRECTIONAL_IMPACT_LOWER_TARGET;
        } else {
            direction = state->direction;
            direction += gDirectionalImpactOffsets[state->impact_index];
            if (direction < 0)
                direction += 4;
            if (direction > 3)
                direction -= 4;
            PlayItemCategoryCue(state->item_ids[0]);
            state->flags |= DIRECTIONAL_IMPACT_TRANSITION_PENDING;
            WriteBattleDirectionStep(direction, &state->step_x, &state->step_z);
            state->actor->x = (((target->x >> 5) - state->step_x) << 5) + 16;
            state->actor->z = (((target->z >> 5) - state->step_z) << 5) + 16;
            state->destination_x = (((target->x >> 5) - state->step_x) << 5) + 16;
            state->destination_z = (((target->z >> 5) - state->step_z) << 5) + 16;
            ApplyActorVisualOperation(state->actor, 7, direction,
                          state->item_ids[!(state->impact_index & 1)]);
            if (state->impact_index + 1 < sizeof(gDirectionalImpactOffsets))
                UpdateBattlePendingHandleFlags(state->actor, 0, 0x1000);
        }
        break;
    }
    case DIRECTIONAL_IMPACT_LOWER_TARGET: {
        DirectionalImpactVerticalMotion *motion;
        s32 moving;

        AdvanceGlobalCoordinateRecord();
        motion = &state->motion;
        motion->height_q8 += motion->velocity_q8;
        motion->velocity_q8 -= 0x99;
        if (motion->landing_height_q8 >= motion->height_q8 && motion->velocity_q8 <= 0) {
            motion->height_q8 = motion->landing_height_q8;
            moving = 0;
        } else {
            moving = 1;
        }
        target->y = state->motion.height_q8 >> 8;
        if (PollBattleRecordHandles(state->actor)) {
            state->actor->flags |= 1;
            state->flags &= ~2;
        }
        if (!moving) {
            func_08141520(0x89);
            ApplyActorVisualOperation(target, 5, target->direction, 0);
            state->effect_x = target->x;
            state->effect_y = target->y;
            state->effect_z = target->z;
            state->effect_parameter_a = 2;
            state->effect_parameter_b = 0;
            AdmitProjectedBattleEffect(effect, state->effect_x, state->effect_y, state->effect_z,
                          state->effect_parameter_a, state->effect_parameter_b);
            state->phase = DIRECTIONAL_IMPACT_WAIT_GLOBAL_COORDINATES;
        }
        break;
    }
    case DIRECTIONAL_IMPACT_WAIT_GLOBAL_COORDINATES:
        if (PollBattleRecordHandles(state->actor)) {
            state->actor->flags |= 1;
            state->flags &= ~2;
        }
        if (AdvanceGlobalCoordinateRecord() == 0) {
            state->actor->flags |= 1;
            state->flags = 0;
            return 0;
        }
        break;
    }
    return 1;
}
