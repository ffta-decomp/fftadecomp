#include "graphics/group_effect_sequence.h"
/* Complete target: [0x080DDF68, 0x080DE074), 268 bytes, 117 instructions. */
#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/080DDF68.c; original notices retained, no additional license grant. */

typedef struct EffectCommandObjectView {
    u8 unknown_00[0x1F];
    s8 direction;
    u8 unknown_20[0x10];
    u32 flags;
} EffectCommandObjectView;

typedef struct EffectSequenceGroupView {
    u32 object_address;
    u8 unknown_04[4];
    s8 direction;
    u8 unknown_09[9];
    u16 item_id;
} EffectSequenceGroupView;

typedef struct EffectSequenceConfigView {
    u32 owner;
    u8 count;
    u8 unknown_05[3];
    u8 *finished;
    const void *entries;
    u16 delay;
    u16 flags;
    s8 special_parameter;
    u8 unknown_15;
    u16 sound;
} EffectSequenceConfigView;

typedef struct EffectSequenceDescriptorView {
    u16 state;
    u16 unknown_02;
    const EffectSequenceConfigView *config;
    u8 unknown_08[0x14];
} EffectSequenceDescriptorView;

typedef u32 (*EffectTaskCallbackView)(void *task, void *descriptor, void *payload);

extern EffectCommandObjectView *GetGroupEffectCommandObject(void *group) __asm__("func_080DD47C");
extern void AddEffectCommandObjectFlags(EffectCommandObjectView *object, u32 mask) __asm__("func_080DD720");
extern EffectSequenceGroupView *EffectSequenceGroupIdentity(void *group) __asm__("func_080A880C");
extern void StartSpriteActionAnimationWideDirectionView(u32 object_address, u16 action, int direction, u16 item_id) __asm__("func_0809836C");
extern EffectCommandObjectView *EffectCommandObjectIdentity(EffectCommandObjectView *object) __asm__("func_080DD350");
extern void ApplyObjectCommandSignedDirectionView(EffectCommandObjectView *object, u16 command, s8 value) __asm__("func_080DE12C");
extern u32 SelectEffectCompletionSoundForItem(void *group, u16 entry, u16 flags) __asm__("func_080DDE1C");
extern u32 RunEffectSpawnSequenceTask(void *task, void *descriptor, void *payload) __asm__("func_080DDC18");
extern void *CreateEffectTaskWithStackDescriptorView(EffectTaskCallbackView callback, u16 payload_size,
                           void *descriptor, void *parent) __asm__("func_08005B6C");

/* The group's +0x12 halfword is an item ID: both the action animator and
 * completion-sound selector consume it. Retain the reload after animation. */
enum {
    COMMAND_SKIP_OBJECT_FLAG2_SET = 0x4000,
    COMMAND_CLEAR_SKIP_FLAG_MASK = 0xBFFF,
    COMMAND_ACTION_ROUTE = 0x8000,
    COMMAND_CLEAR_ACTION_ROUTE_MASK = 0x7FFF,
    EFFECT_COMMAND_OBJECT_FLAG2 = 2,
    EFFECT_SEQUENCE_SPECIAL_FLAG = 1,
    EFFECT_SEQUENCE_CLEAR_SPECIAL_MASK = 0xFFFE,
    EFFECT_SEQUENCE_PAYLOAD_BYTES = 0x2C
};

/* Sends a command to the group's object and reports the record's item ID.
 * func_080DE524 repeats this block instruction for instruction
 * (0x080DE560..0x080DE5CE against 0x080DDF90..0x080DDFFE here), with the
 * item_id pointer held in r7 (sp+0x34 here, sp there; 080DE524 never reads
 * its slot back). */
static inline EffectCommandObjectView *SendGroupCommandAndReadItemId(void *group, u16 command,
                                          u16 *item_id)
{
    EffectCommandObjectView *object;

    *item_id = 0;
    object = GetGroupEffectCommandObject(group);

    if (!(command & COMMAND_SKIP_OBJECT_FLAG2_SET))
        AddEffectCommandObjectFlags(object, EFFECT_COMMAND_OBJECT_FLAG2);
    else
        command &= COMMAND_CLEAR_SKIP_FLAG_MASK;

    if (command & COMMAND_ACTION_ROUTE) {
        EffectSequenceGroupView *record = EffectSequenceGroupIdentity(group);

        command &= COMMAND_CLEAR_ACTION_ROUTE_MASK;
        StartSpriteActionAnimationWideDirectionView(record->object_address, command, record->direction,
                      record->item_id);
        *item_id = record->item_id;
    } else {
        ApplyObjectCommandSignedDirectionView(object, command, EffectCommandObjectIdentity(object)->direction);
    }
    return object;
}


void *StartGroupCommandEffectSequence(void *group, EffectCommandObjectView **out, u16 command, u8 count,
                    u8 *finished, const void *entries, u16 flags, u16 delay,
                    void *parent)
{
    EffectSequenceDescriptorView descriptor;
    EffectSequenceConfigView config;
    u16 item_id;
    EffectCommandObjectView *object;

    object = SendGroupCommandAndReadItemId(group, command, &item_id);
    if (out)
        *out = object;
    config.owner = (u32)object;
    config.count = count;
    config.finished = finished;
    config.entries = entries;
    config.delay = delay;
    config.flags = flags;
    if (flags & EFFECT_SEQUENCE_SPECIAL_FLAG) {
        config.special_parameter = 0;
        config.sound = SelectEffectCompletionSoundForItem(group, item_id, config.flags);
        if (config.sound == 0)
            config.flags &= EFFECT_SEQUENCE_CLEAR_SPECIAL_MASK;
    }
    descriptor.config = &config;
    return CreateEffectTaskWithStackDescriptorView(RunEffectSpawnSequenceTask, EFFECT_SEQUENCE_PAYLOAD_BYTES, &descriptor, parent);
}
