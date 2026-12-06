#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/0810E738.c; original notices retained, no additional license grant. */
#include "graphics/effect_script_tasks.h"
#include "graphics/display_control_shadow.h"

typedef struct AlternateBgEffectDescriptor {
    u16 phase;
    u8 unknown_02[2];
    void *actor;
    u8 unknown_08[12];
    u16 instance_index;
    u16 variant;
} AlternateBgEffectDescriptor;

typedef struct AlternateBgEffectPayload {
    u8 instance_index;
    u8 background_layer;
    u8 palette_bank;
    u8 variant;
    s16 x;
    s16 y;
    void *actor;
    void *projected_actor;
    u8 position_output[8];
    void *position_task;
    void *blend_task;
    void *palette_resource_task;
    void *script_task;
    void *stage_task;
} AlternateBgEffectPayload;

extern u16 EffectPaletteBanks[][16] __asm__("data_03003860");
extern const u8 BackgroundPositionDefinition[] __asm__("data_088F46F0");
extern const u8 VariantZeroPaletteSequence[] __asm__("data_08949F68");
extern const u8 OtherVariantPaletteSequence[] __asm__("data_0894CE14");
extern const u8 BackgroundBlendSequence[] __asm__("data_0894D69C");
extern const u8 BackgroundPositionSequence[] __asm__("data_083A2C90");
extern const u8 BackgroundStageSequence[] __asm__("data_083A2CFC");
extern const u8 VariantActorScripts[][20] __asm__("data_083A2CC0");

extern void *ProjectActorWithDefaultTransition(void *, s16 *, s16 *, s16 *) __asm__("func_080DD748");
extern void BiosCpuSet(const void *, void *, u32) __asm__("func_0814186C");
extern void ConfigureBackgroundLayerFromPosition(const void *, u8, u8, s16, s16, u16) __asm__("func_080D7220");
extern void *CreatePaletteResourceTask(const void *, void *) __asm__("func_080D4704");
extern void SetPaletteResourceTaskBank(void *, u16) __asm__("func_080D47DC");
extern void *CreateBlendSequenceTask(const void *, void *) __asm__("func_080D3E9C");
extern void SetBlendTaskTargets(void *, u8, u8) __asm__("func_080D3F84");
extern void *CreatePositionedDefinitionTask(s16, s16, u16, u8, u16, void *, const void *, void *) __asm__("func_080D6098");
extern void *CreateDefinitionStageTask(const void *, u8, u16, u16, void *) __asm__("func_080DFD8C");
extern u8 ActorHasNegativeFlaggedValue(const void *) __asm__("func_080DD5EC");

extern void *ReleaseCompletedBlendTask(void *) __asm__("func_080D3F08");
extern void *ReleaseCompletedPaletteResourceTask(void *) __asm__("func_080D4774");
extern u32 GetBackgroundEnableMask(u8) __asm__("func_080035A8");
extern void *ReleaseCompletedPositionTask(void *) __asm__("func_080D6134");
extern void *ReleaseCompletedActorScriptTask(void *) __asm__("func_080DBA5C");

/* Poll order is significant: blend, palette resource, position, then actor
 * script. The stage task is created here but is not polled by this callback.
 * Helper declarations retain this caller's widths and return-value views. */
u32 RunAlternateBgActorEffectTask(void *task, AlternateBgEffectDescriptor *descriptor,
    AlternateBgEffectPayload *payload) __asm__("func_0810E738");
u32 RunAlternateBgActorEffectTask(void *task, AlternateBgEffectDescriptor *descriptor, AlternateBgEffectPayload *payload)
{
    switch (descriptor->phase) {
    case 0: {
        payload->instance_index = descriptor->instance_index;
        payload->variant = descriptor->variant;
        payload->actor = descriptor->actor;
        payload->background_layer = 2;
        if (payload->instance_index & 1)
            payload->background_layer = 3;
        /* At 0810E78A the palette_bank store precedes a fresh byte load and
         * second parity mask at 0810E792. Both instance_index parities use bank 6. */
        payload->palette_bank = 6;
        if (payload->instance_index & 1)
            payload->palette_bank = 6;
        payload->projected_actor = ProjectActorWithDefaultTransition(payload->actor, &payload->x,
                                          &payload->y, 0);
        {
            u16 fill = 0;
            BiosCpuSet(&fill, EffectPaletteBanks[payload->palette_bank], 0x01000010);
        }
        break;
    }
    case 0x100: {
        u8 variant;
        s32 flags;
        /* 0810E866..0810E86C combines the two effect flags in the
         * outgoing fifth argument. */
        flags = 4;
        ConfigureBackgroundLayerFromPosition(BackgroundPositionDefinition, 0, payload->background_layer, payload->x,
                      (s16)(payload->y - 4), 0);
        if (payload->variant == 0)
            payload->palette_resource_task = CreatePaletteResourceTask(VariantZeroPaletteSequence, task);
        else
            payload->palette_resource_task = CreatePaletteResourceTask(OtherVariantPaletteSequence, task);
        SetPaletteResourceTaskBank(payload->palette_resource_task, payload->palette_bank);
        payload->blend_task = CreateBlendSequenceTask(BackgroundBlendSequence, task);
        SetBlendTaskTargets(payload->blend_task, 12, 255);
        payload->position_task = CreatePositionedDefinitionTask(payload->x, (s16)(payload->y - 4),
            0, 1, 2, payload->position_output, BackgroundPositionSequence, task);
        payload->stage_task = CreateDefinitionStageTask(BackgroundStageSequence, 1, 12, 0, task);
        variant = payload->variant;
        if (variant == 1 && ActorHasNegativeFlaggedValue(payload->actor))
            variant = 2;
        payload->script_task = CreateEffectScriptOrCommand21Task(payload->actor, VariantActorScripts[variant],
                                            12, 60, flags | 8, task, 60);
        descriptor->phase++;
        break;
    }
    case 0x101: {
        u8 had_palette_resource_task;
        payload->blend_task = ReleaseCompletedBlendTask(payload->blend_task);
        if (payload->blend_task)
            break;
        had_palette_resource_task = payload->palette_resource_task != 0;
        payload->palette_resource_task = ReleaseCompletedPaletteResourceTask(payload->palette_resource_task);
        if (payload->palette_resource_task)
            break;
        if (had_palette_resource_task) {
            u32 mask = GetBackgroundEnableMask(payload->background_layer);
            g_control_flags_03000940.display &= ~mask;
        }
        payload->position_task = ReleaseCompletedPositionTask(payload->position_task);
        if (!payload->position_task)
            descriptor->phase++;
        break;
    }
    case 0x102:
        payload->script_task = ReleaseCompletedActorScriptTask(payload->script_task);
        if (!payload->script_task)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
