/* Complete target [0x08127458, 0x08127592): 314 bytes.
 * f0 b5 57 46 4e 46 45 46 e0 b4 82 b0 06 1c b1 7b cc 09 7f 20 08 40 b0 73
 * 71 68 08 22 88 5e 80 46 08 23 f0 5e 0c 23 ca 5e 91 46 0a 22 b1 5e 43 46
 * 1b 18 9a 46 4a 46 52 18 01 92 03 1c 43 43 18 1c 0a 1c 4a 43 11 1c 40 18
 * 1a f0 fa f9 00 04 02 0c 00 2c 0e d0 b4 89 10 1c 21 1c 1b f0 01 f9 00 04
 * 07 0c 20 1c 00 21 03 0c 0a 04 19 1c 11 43 00 04 15 e0 b7 89 10 1c 00 21
 * 03 0c 0a 04 19 1c 11 43 00 04 03 0c 0a 04 19 1c 11 43 00 04 3a 1c 00 23
 * 15 0c 1c 04 2b 1c 23 43 12 04 1a f0 c5 fe b0 64 f1 64 30 1c 18 30 41 46
 * 52 46 13 04 1b 14 3c 04 24 14 00 94 00 22 e0 f6 87 f8 30 1c 30 30 49 46
 * 01 9a 13 04 1b 14 00 94 00 22 e0 f6 7d f8 1c 23 f0 5e 18 22 b1 5e 40 1a
 * 01 21 00 28 02 da 01 23 5b 42 19 1c 31 74 34 21 70 5e 30 22 b1 5e 40 1a
 * 01 21 00 28 02 da 01 23 5b 42 19 1c 71 74 70 68 0e 22 b2 56 01 21 00 23
 * 70 f7 04 ff 70 68 00 21 02 22 73 f7 01 f8 70 68 72 f7 e4 ff 01 1c f1 73
 * 08 06 00 28 01 d0 48 1e f0 73 02 b0 38 bc 98 46 a1 46 aa 46 f0 bc 01 bc
 * 00 47
 */
#include "abi/upstream/shubshub/headers-a750d262f7f6/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit 2a176d9897f1543b5742d0a2825214a4484c0649; src/08127458.c; SHA256 5b9fe110dec28663ea33d844a56055966256a75a16b0be4ee78c2070654dba10; upstream contributors; original notices retained; no additional license grant inferred. */

typedef signed long long s64;

typedef struct {
    u8 unknown_00[6];
    u8 complete;
} PlanarMotionCompletionView;

typedef struct {
    u8 unknown_00[8];
    s16 x;
    u16 height;
    s16 y;
} PlanarMotionObjectView;

typedef struct PlanarMotionCoordinateStep {
    u16 first;
    u16 second;
    u16 target_first;
    u16 target_second;
    u16 step_first;
    u16 step_second;
    s16 delta_first;
    s16 delta_second;
    s16 error;
    s16 half_second;
    s16 remaining;
} PlanarMotionCoordinateStep;

typedef struct {
    PlanarMotionCompletionView *completion;
    PlanarMotionObjectView *object;
    s16 x;
    s16 y;
    u16 speed_or_duration;
    u8 flags;
    u8 sequence_index;
    s8 direction_x;
    s8 direction_y;
    u8 unknown_12[6];
    PlanarMotionCoordinateStep x_step;
    PlanarMotionCoordinateStep y_step;
    s64 step_q16;
} BattlePlanarMotionState;

extern u32 BiosSqrt(u32 value) __asm__("func_08141898");
extern s32 SignedDivide32(s32 numerator, s32 denominator) __asm__("func_081426B8");
extern s64 SignedDivide64(s64 numerator, s64 denominator) __asm__("func_08142280");
extern void InitializeCoordinateStep(PlanarMotionCoordinateStep *state, s16 first, s16 second,
                          s16 target_first, s16 target_second) __asm__("func_08007620");
extern void ConfigureBattleActorVisualAction(void *object, u16 action, s8 direction, u16 option) __asm__("func_0809836C");
extern void UpdateBattlePendingHandleFlags(void *object, u32 clear, u32 set) __asm__("func_0809A570");
extern u32 ReadBattleActorSequenceIndex(PlanarMotionObjectView *object) __asm__("func_0809A53C");

void InitializeBattleObjectPlanarMotion(BattlePlanarMotionState *state) __asm__("func_08127458");
void InitializeBattleObjectPlanarMotion(BattlePlanarMotionState *state)
{
    u32 mode = state->flags >> 7;
    s32 start_x;
    s32 start_y;
    s32 delta_x;
    s32 delta_y;
    s32 target_x;
    s32 target_y;
    u16 distance;
    u16 duration;

    state->flags &= 0x7F;
    start_x = state->object->x;
    delta_x = state->x;
    start_y = state->object->y;
    delta_y = state->y;
    target_x = start_x + delta_x;
    target_y = start_y + delta_y;
    distance = BiosSqrt(delta_x * delta_x + delta_y * delta_y);
    if (mode) {
        /* One load (ldrh r4 at 0x081274AC) feeds both the divisor and,
         * after the call, the step_q16 at 0x081274BA. */
        u16 speed = state->speed_or_duration;

        duration = SignedDivide32(distance, speed);
        state->step_q16 = (s64)speed << 16;
    } else {
        duration = state->speed_or_duration;
        /* Two separate 64-bit shifts by 16 (0x081274CE-0x081274E2): the
         * distance is made 16.16 fixed point, then shifted again for the
         * fixed-point quotient, as in func_08127C94. */
        state->step_q16 = SignedDivide64(((s64)distance << 16) << 16,
                                    (s64)duration << 16);
    }
    InitializeCoordinateStep(&state->x_step, start_x, 0, target_x, duration);
    InitializeCoordinateStep(&state->y_step, start_y, 0, target_y, duration);
    state->direction_x = (s16)state->x_step.target_first -
                         (s16)state->x_step.first < 0 ? -1 : 1;
    state->direction_y = (s16)state->y_step.target_first -
                         (s16)state->y_step.first < 0 ? -1 : 1;
    ConfigureBattleActorVisualAction(state->object, 1, state->flags, 0);
    UpdateBattlePendingHandleFlags(state->object, 0, 2);
    state->sequence_index = ReadBattleActorSequenceIndex(state->object);
    if (state->sequence_index != 0)
        state->sequence_index--;
}
