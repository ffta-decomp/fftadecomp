/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0811C6B0.c
 * Original SHA-256: 3fa045716038209cdfa184ad31a5487ea9d0c388242ca586cddb5642a5e13d13
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Target: complete [0x0811C6B0, 0x0811C85E), 430 bytes, 215 halfwords.
typedef struct {
    void *object;
    u8 angle;
    u8 unknown_05[3];
} OrbitObjectView;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} OrbitRadiusRampView;

typedef struct EightObjectOrbitPayload {
    u16 timer;
    u8 unknown_02[6];
    OrbitObjectView orbits[8];
    OrbitRadiusRampView radius_ramp;
    void *object;
} EightObjectOrbitPayload;

typedef struct EightObjectOrbitDescriptor {
    u16 phase;
    u16 unknown_02;
    void *object;
} EightObjectOrbitDescriptor;

extern const u8 OrbitObjectPackedResource[] __asm__("data_08507EE8");

extern void *CreateOrbitObjectFromPackedResourceCallerView(const void *, u16, s16, s16, u16, u8, u8, u32) __asm__("func_080D5CC0");
extern void SetObjectAnimationRepeatCount(void *, s16) __asm__("func_0801121C");
extern void InitializeOrbitRadiusRamp(OrbitRadiusRampView *, s16, s16, s16) __asm__("func_080E0608");
extern void AdvanceOrbitRadiusRamp(OrbitRadiusRampView *) __asm__("func_080E064C");
extern u8 IsOrbitRadiusRampComplete(OrbitRadiusRampView *) __asm__("func_080E0690");
extern void UpdateEightObjectOrbitPositions(OrbitObjectView *, u8) __asm__("func_0811C644");
extern u16 RequestCoordinateTransitionCallerView(s16, s16, u16) __asm__("func_0801BB0C");
extern void ProjectTargetRecordPosition(void *, s16 *, s16 *) __asm__("func_080DBDC8");
extern void ComputeTargetBackgroundScroll(void *, s16, s16, s16 *, s16 *) __asm__("func_080DC224");
extern void SetBackgroundHorizontalOffset(s16, u8) __asm__("func_08003508");
extern void SetBackgroundVerticalOffset(s16, u8) __asm__("func_08003558");
extern u8 ReadCoordinateTransitionActive(void) __asm__("func_0801BDB0");
extern void ReleaseDefinitionObject(void *) __asm__("func_08011428");

/* Expand the ring, wait for the coordinate transition while following the
 * target on BG3, then contract and release its eight objects. The ramp and
 * packed-resource declarations retain this caller's signed and wide views. */
int RunEightObjectOrbitEffectTask(void *owner, EightObjectOrbitDescriptor *command,
    EightObjectOrbitPayload *state) __asm__("func_0811C6B0");
int RunEightObjectOrbitEffectTask(void *owner, EightObjectOrbitDescriptor *command, EightObjectOrbitPayload *state)
{
    s16 x;
    s16 y;

    switch (command->phase) {
    case 0:
        state->object = command->object;
        state->timer = 25;
        break;
    case 1:
        break;
    case 0x100:
        if (--state->timer == 0) {
            u8 i;
            u8 angle = 0;
            for (i = 0; i < 8; i++) {
                void *sprite = CreateOrbitObjectFromPackedResourceCallerView(OrbitObjectPackedResource, 0, 120, 64, 0x3e0, 6, 0, 0);
                state->orbits[i].object = sprite;
                SetObjectAnimationRepeatCount(sprite, -1);
                state->orbits[i].angle = angle;
                angle += 0x20;
            }
            InitializeOrbitRadiusRamp(&state->radius_ramp, 0, 64, 44);
            command->phase++;
        }
        break;
    case 0x101:
        AdvanceOrbitRadiusRamp(&state->radius_ramp);
        UpdateEightObjectOrbitPositions(state->orbits, state->radius_ramp.current);
        if (IsOrbitRadiusRampComplete(&state->radius_ramp)) {
            RequestCoordinateTransitionCallerView(56, 208, 40);
            command->phase++;
        }
        break;
    case 0x102:
        UpdateEightObjectOrbitPositions(state->orbits, state->radius_ramp.current);
        ProjectTargetRecordPosition(state->object, &x, &y);
        ComputeTargetBackgroundScroll(state->object, x, y, &x, &y);
        SetBackgroundHorizontalOffset(x, 3);
        SetBackgroundVerticalOffset(y, 3);
        if (!ReadCoordinateTransitionActive()) {
            InitializeOrbitRadiusRamp(&state->radius_ramp, 64, 0, 44);
            command->phase++;
        }
        break;
    case 0x103:
        AdvanceOrbitRadiusRamp(&state->radius_ramp);
        UpdateEightObjectOrbitPositions(state->orbits, state->radius_ramp.current);
        if (IsOrbitRadiusRampComplete(&state->radius_ramp)) {
            u8 i;
            for (i = 0; i < 8; i++) {
                ReleaseDefinitionObject(state->orbits[i].object);
                state->orbits[i].object = 0;
            }
            command->phase = 2;
        }
        break;
    }
    return 0;
}
