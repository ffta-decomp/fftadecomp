#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/080DCFE4.c; original notices retained, no additional license grant. */
#include "graphics/effect_script_tasks.h"

typedef struct EffectOwnerScriptRouteView {
    void *command_record;
    u8 unknown_04[8];
    u16 flags;
} EffectOwnerScriptRouteView;

typedef struct EffectScriptStartParametersView {
    void *owner;
    u8 kind;
    u8 unknown_05;
    u8 unknown_06;
    u8 unknown_07;
    const void *script;
} EffectScriptStartParametersView;

typedef struct Command21SeedView {
    void *command_record;
    u8 command;
    u8 post_wait;
    u16 command_mode;
    u16 initial_wait;
} Command21SeedView;

typedef struct EffectTaskStartDescriptorView {
    u8 unknown_00[4];
    void *data;
    u8 unknown_08[12];
    u16 field_14;
    u16 field_16;
    u8 unknown_18[4];
} EffectTaskStartDescriptorView;

typedef u32 (*EffectTaskCallbackView)(void *task, void *descriptor, void *payload);

u32 RunEffectScriptTask(void *task, void *descriptor, void *payload) __asm__("func_080DC55C");
u32 RunStagedCommandTaskUnsignedView(void *task, void *descriptor, void *payload) __asm__("func_080DCAD4");
void *CreateEffectTaskWithStackDescriptorView(EffectTaskCallbackView callback, u16 payload_size,
                    void *descriptor, void *parent) __asm__("func_08005B6C");

/* The descriptor field at +0x14 is script delay for DC55C, options for
 * DCAD4. Keep both stack layouts and their uninitialized bytes distinct. */
enum {
    OWNER_SCRIPT_ROUTE_BIT = 7,
    EFFECT_SCRIPT_PAYLOAD_BYTES = 0x38,
    COMMAND21_PAYLOAD_BYTES = 0xC,
    COMMAND21_POST_WAIT_FRAMES = 0x1E,
    COMMAND21_CODE = 0x15
};

static inline u8 ReadOwnerScriptRouteBit(const EffectOwnerScriptRouteView *object)
{
    return (object->flags >> OWNER_SCRIPT_ROUTE_BIT) & 1;
}

static inline u8 OwnerUsesScriptRoute(const EffectOwnerScriptRouteView *object)
{
    s8 temp = ReadOwnerScriptRouteBit(object);
    u8 result = 0;

    if (temp == 1)
        result = 1;
    return result;
}

typedef struct Command21StartFrameView {
    EffectTaskStartDescriptorView descriptor;
    Command21SeedView payload;
} Command21StartFrameView;

static inline void *StartEffectScriptTask(EffectScriptStartParametersView *parameters, u16 script_delay,
                               u16 options, void *parent)
{
    EffectTaskStartDescriptorView descriptor;

    descriptor.field_14 = script_delay;
    descriptor.field_16 = options;
    descriptor.data = parameters;
    return CreateEffectTaskWithStackDescriptorView(RunEffectScriptTask, EFFECT_SCRIPT_PAYLOAD_BYTES, &descriptor, parent);
}

static inline void *StartCommand21Task(void *record, u8 command, u16 options, u16 initial_wait,
                                void *parent)
{
    Command21StartFrameView frame;
    u8 post_wait = COMMAND21_POST_WAIT_FRAMES;
    Command21SeedView *payload;

    frame.payload.command_record = record;
    payload = &frame.payload;
    payload->command = command;
    payload->command_mode = 0;
    payload->post_wait = post_wait;
    payload->initial_wait = initial_wait;
    frame.descriptor.field_14 = options;
    frame.descriptor.data = payload;
    return CreateEffectTaskWithStackDescriptorView(RunStagedCommandTaskUnsignedView, COMMAND21_PAYLOAD_BYTES, &frame.descriptor, parent);
}

void *CreateEffectScriptOrCommand21Task(void *owner, const void *script, u8 kind,
                    u16 script_delay, u16 options, void *parent, s16 fallback_wait)
{
    EffectOwnerScriptRouteView *object = owner;
    EffectScriptStartParametersView parameters;
    u8 flagged = OwnerUsesScriptRoute(object);

    if (flagged) {
        if (script == 0)
            return 0;
        parameters.owner = object;
        parameters.kind = kind;
        parameters.unknown_05 = 6;
        parameters.unknown_06 = 4;
        parameters.unknown_07 = 6;
        parameters.script = script;
        return StartEffectScriptTask(&parameters, script_delay, options, parent);
    } else {
        s16 initial_wait = fallback_wait;

        if (initial_wait == -1)
            return 0;
        return StartCommand21Task(object->command_record, COMMAND21_CODE, options, initial_wait, parent);
    }
}
