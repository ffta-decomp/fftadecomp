#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, src/0810578C.c; original notices retained, no additional license grant. */
#include "graphics/effect_script_tasks.h"

// Target: complete [0x0810578C, 0x08105930), 420 bytes, 210 instructions.
// These are offset views, not recovered original object declarations or
// extents.  Helper returns, storage effects and ABI preservation remain
// opaque; later phases and valid handles are independent premises.

typedef struct TimedActorEffectDescriptor {
    u16 phase;
    u16 unknown_02;
    void *actor;
    u8 *timed_signal;
    u8 unknown_0c[8];
    u16 selector;
    u16 flag;
} TimedActorEffectDescriptor;

typedef struct {
    s32 unknown_00;
    s32 unknown_04;
} CameraBoundsWordsView;

typedef struct TimedActorEffectPayload {
    u8 flag;
    u8 unknown_01;
    u16 signal_countdown;
    s16 x;
    s16 y;
    u8 selector;
    u8 unknown_09[3];
    u8 *timed_signal;
    void *actor;
    u32 projection_result_word;
    u8 position_output[8];
    void *position_task;
    void *actor_script_task;
    u8 script_prefix[2];
    u16 script_value_02;
    u8 unknown_2c[4];
    u8 script_flag_08;
    u8 script_value_09;
    u8 unknown_32[10];
    void *stage_task;
} TimedActorEffectPayload;

typedef void (*EffectBytesCopier)(void *, const void *, u32);

/* Observed address bindings only; original asset extents are unknown. */
extern EffectBytesCopier const EffectByteCopiers[] __asm__("data_0836D4BC");
extern const u8 TimedActorScriptSeed[] __asm__("data_0839FD40");
extern const u8 SelectedScriptValue02[] __asm__("data_0839FD54");
extern const u8 SelectedOptionalScriptValue09[] __asm__("data_0839FD5C");
extern const CameraBoundsWordsView TimedActorCameraArea __asm__("data_08149E44");
extern const CameraBoundsWordsView TimedActorCameraAdjustment __asm__("data_08149E4C");
extern const u8 TimedActorStageSequence[] __asm__("data_0839FDE8");
extern const u8 TimedActorPositionSequence[] __asm__("data_0839FD10");

extern void *GetOptionalActorTargetRecord(void *) __asm__("func_080DD4C4");
extern u8 RequestCameraAdjustmentForActorBounds(void *, const CameraBoundsWordsView *, u8, const CameraBoundsWordsView *) __asm__("func_080DBF90");
extern u8 ReadDefinitionReadiness(void) __asm__("func_080D8B4C");
extern u32 ProjectActorWithDefaultTransition(void *, s16 *, s16 *, u32) __asm__("func_080DD748");

extern void *CreateDefinitionStageTask(const void *, u8, u16, u16, void *) __asm__("func_080DFD8C");
extern u8 TestActorRouteFlag7(void *) __asm__("func_080DD580");
extern void *CreatePositionedDefinitionTask(s16, s16, u16, u8, u16, void *, const void *, void *) __asm__("func_080D6098");
extern void *ReleaseCompletedPositionTask(void *) __asm__("func_080D6134");
extern void *ReleaseCompletedActorScriptTask(void *) __asm__("func_080DBA5C");

/* The signal follows its countdown, independently of child-task completion.
 * The 20-byte script seed spans the existing fields beginning at +0x28;
 * retain this partial view and the original optional-value overwrite order.
 * The stage task is created here but is not polled by this callback. */
u32 RunTimedActorScriptAndPositionEffectTask(void *task,
    TimedActorEffectDescriptor *descriptor, TimedActorEffectPayload *payload)
    __asm__("func_0810578C");
u32 RunTimedActorScriptAndPositionEffectTask(void *task, TimedActorEffectDescriptor *descriptor,
                  TimedActorEffectPayload *payload)
{
    CameraBoundsWordsView area;
    CameraBoundsWordsView adjustment;
    void *object;
    u16 mode;

    switch (descriptor->phase) {
    case 0:
        payload->selector = descriptor->selector;
        payload->flag = descriptor->flag;
        payload->actor = descriptor->actor;
        payload->timed_signal = descriptor->timed_signal;
        EffectByteCopiers[0](payload->script_prefix, TimedActorScriptSeed, 0x14);
        payload->script_value_02 = SelectedScriptValue02[payload->selector];
        if (SelectedOptionalScriptValue09[payload->selector] != 0xFF) {
            payload->script_flag_08 = 1;
            payload->script_value_09 = SelectedOptionalScriptValue09[payload->selector];
        }
        object = GetOptionalActorTargetRecord(payload->actor);
        area = TimedActorCameraArea;
        adjustment = TimedActorCameraAdjustment;
        RequestCameraAdjustmentForActorBounds(object, &area, 1, &adjustment);
        break;
    case 0x100:
        if (ReadDefinitionReadiness() != 0)
            break;
        payload->projection_result_word = ProjectActorWithDefaultTransition(payload->actor,
            &payload->x, &payload->y, 0);
        descriptor->phase++;
        break;
    case 0x101:
        payload->signal_countdown = 0x28;
        mode = (payload->flag & 1) ? 2 : 4;
        payload->actor_script_task = CreateEffectScriptOrCommand21Task(payload->actor,
            payload->script_prefix, 12, 0x28, mode, task, 30);
        mode = (payload->flag & 1) ? 8 : 0x10;
        payload->stage_task = CreateDefinitionStageTask(TimedActorStageSequence, 1, mode | 4, 0,
            task);
        if (TestActorRouteFlag7(payload->actor) != 0)
            payload->signal_countdown -= 10;
        payload->position_task = CreatePositionedDefinitionTask(payload->x, payload->y,
            0, 1, 2, payload->position_output, TimedActorPositionSequence, task);
        descriptor->phase++;
        break;
    case 0x102:
        if (payload->signal_countdown != 0) {
            if (--payload->signal_countdown == 0)
                *payload->timed_signal = 1;
        }
        payload->position_task = ReleaseCompletedPositionTask(payload->position_task);
        if (payload->position_task != 0)
            break;
        payload->actor_script_task = ReleaseCompletedActorScriptTask(payload->actor_script_task);
        if (payload->actor_script_task == 0)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
