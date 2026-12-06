/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080E6714.c
 * Original SHA-256: ad61c446d37003498f2b7bd536e82b13ec63e136c2454db6483a26ed0274b34e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

enum VariantDefinitionEffectPhase {
    VARIANT_EFFECT_INITIALIZE = 0,
    VARIANT_EFFECT_CREATE_CHILDREN = 256,
    VARIANT_EFFECT_WAIT_AUXILIARY_AND_POSITIONED = 257,
    VARIANT_EFFECT_WAIT_EFFECT_TASK = 258,
    VARIANT_EFFECT_COMPLETE = 2,
};

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    void *object;
    u8 unknown_08[12];
    u16 flags;
    u16 variant;
} VariantDefinitionEffectEvent;

typedef struct {
    u8 flags;
    u8 variant;
    s16 x;
    s16 y;
    u8 unknown_06[2];
    void *object;
    void *underlying;
    void *resource;
    u8 positioned_task_output[12];
    void *positioned_task;
    void *auxiliary_task;
    void *palette_tasks[2];
    void *effect_task;
    void *stage_task;
} VariantDefinitionEffectWork;

typedef struct PositionSourceLink PositionSourceLink;
extern PositionSourceLink *ProjectActorWithDefaultTransition(PositionSourceLink *object, s16 *first, s16 *second, s16 *third) __asm__("func_080DD748");
extern void CopyDefinitionPaletteRows(const void *record, u8 slot, u8 bank, u8 first, u8 count) __asm__("func_080D45D0");
extern void ConfigureDefinitionResourceCoordinates(u8 first, u8 second, u16 third, s16 x, s16 y) __asm__("func_080D49FC");
extern void *CreateDefinitionResource(u8 first, const void *record, u16 value, u8 mode) __asm__("func_080D4B64");
extern void SetDefinitionResourceFlag0100(void *resource, u8 enabled) __asm__("func_0800BDA4");
extern u32 GetDisplayShadowHighBitMask(u8 index) __asm__("func_080035A8");
extern void *CreatePositionedDefinitionTask(s16 x, s16 y, s16 z, u8 mode, u16 count,
                         void *buffer, const void *records, void *parent) __asm__("func_080D6098");
extern void *CreateDefinitionAuxiliaryTask(const void *record, void *parent) __asm__("func_080D3E9C");
extern void *CreateDefinitionPaletteTask(const void *record, void *parent) __asm__("func_080D4704");
extern void SetPaletteTaskPayloadBitZero(void *child, u8 enabled) __asm__("func_080D47A0");
extern void *CreateScriptedOrDelayedDefinitionEffect(void *object, const void *record, u8 count,
                         u16 delay, u16 flags, void *parent, s16 value) __asm__("func_080DCFE4");
extern void *CreateDefinitionStageTask(const void *record, u8 count, u16 flags,
                         u16 delay, void *parent) __asm__("func_080DFD8C");
extern void *PollAndReleaseDefinitionTask(void *child) __asm__("func_080D3F08");
extern void RemoveAndClearTaskHandles(void **children, u16 count) __asm__("func_080D4938");
extern void func_080D4D14(void *resource, u8 mode);
extern void *PollAndReleaseProjectedEffect(void *child) __asm__("func_080D6134");
extern void *PollAndReleaseEffectTask(void *child) __asm__("func_080DBA5C");

extern const u8 gVariantEffectPaletteRows[] __asm__("g_object_088EA31C");
extern const u8 gVariantEffectResourceDefinition[] __asm__("g_object_088EDB7C");
extern const u8 gVariantEffectPositionDefinitionIds[] __asm__("g_object_083974D0");
extern const void *const gVariantEffectPositionSequences[] __asm__("g_object_083974C8");
extern const u8 gVariantEffectAuxiliarySequence[] __asm__("g_object_0894D7BC");
extern const u8 gVariantEffectFirstPaletteSequence[] __asm__("g_object_08949554");
extern const u8 gVariantEffectSecondPaletteSequence[] __asm__("g_object_08949564");
extern const u8 gVariantEffectScriptRecords[] __asm__("g_object_083974D4");
extern const void *const gVariantEffectStageSequences[] __asm__("g_object_0839750C");
extern u16 g_control_flags_03000940;

/* Ordinary helper views are conditional on the complete saved entries.
 * Symbol names identify observed points; table bounds, object validity and
 * asynchronous storage lifetime remain caller premises. DD748 retains the
 * defining pointer-output interface. The child-presence byte is a 0/1 value.
 */
u32 StepVariantDefinitionEffect(void *task, void *descriptor_arg, void *payload_arg) __asm__("func_080E6714");
u32 StepVariantDefinitionEffect(void *task, void *descriptor_arg, void *payload_arg)
{
    VariantDefinitionEffectEvent *descriptor = descriptor_arg;
    VariantDefinitionEffectWork *work = payload_arg;
    u16 flags;
    u8 had_auxiliary;

    switch (descriptor->phase) {
    case VARIANT_EFFECT_INITIALIZE:
        work->flags = descriptor->flags;
        work->variant = descriptor->variant;
        work->object = descriptor->object;
        work->underlying = ProjectActorWithDefaultTransition(work->object, &work->x, &work->y, 0);
        if (work->variant == 0)
            CopyDefinitionPaletteRows(gVariantEffectPaletteRows, 6, 0, 0, 1);
        else
            CopyDefinitionPaletteRows(gVariantEffectPaletteRows, 6, 0, 2, 1);
        break;
    case VARIANT_EFFECT_CREATE_CHILDREN:
        ConfigureDefinitionResourceCoordinates(0, 2, 0, work->x, work->y);
        work->resource = CreateDefinitionResource(0, gVariantEffectResourceDefinition, 0x3C6, 6);
        SetDefinitionResourceFlag0100(work->resource, 1);
        {
            u32 mask = GetDisplayShadowHighBitMask(2);
            u16 shadow = g_control_flags_03000940;
            shadow |= mask;
            g_control_flags_03000940 = shadow;
        }
        work->positioned_task = CreatePositionedDefinitionTask(
            work->x, work->y, 0, 1, gVariantEffectPositionDefinitionIds[work->variant],
            work->positioned_task_output, gVariantEffectPositionSequences[work->variant], task);
        work->auxiliary_task = CreateDefinitionAuxiliaryTask(gVariantEffectAuxiliarySequence, task);
        work->palette_tasks[0] = CreateDefinitionPaletteTask(gVariantEffectFirstPaletteSequence, task);
        work->palette_tasks[1] = CreateDefinitionPaletteTask(gVariantEffectSecondPaletteSequence, task);
        SetPaletteTaskPayloadBitZero(work->palette_tasks[0], 1);
        SetPaletteTaskPayloadBitZero(work->palette_tasks[1], 1);
        flags = (work->flags & 1) ? 4 : 2;
        work->effect_task = CreateScriptedOrDelayedDefinitionEffect(
            work->object, gVariantEffectScriptRecords + 20 * work->variant,
            12, 50, flags, task, 50);
        flags = (work->flags & 1) ? 0x10 : 8;
        work->stage_task = CreateDefinitionStageTask(
            gVariantEffectStageSequences[work->variant], 1, flags | 4, 0, task);
        descriptor->phase++;
        break;
    case VARIANT_EFFECT_WAIT_AUXILIARY_AND_POSITIONED:
        had_auxiliary = work->auxiliary_task != 0;
        work->auxiliary_task = PollAndReleaseDefinitionTask(work->auxiliary_task);
        if (work->auxiliary_task == 0) {
            if (had_auxiliary) {
                RemoveAndClearTaskHandles(work->palette_tasks, 2);
                func_080D4D14(work->resource, 0);
                work->resource = 0;
                {
                    u32 mask = GetDisplayShadowHighBitMask(2);
                    u16 shadow = g_control_flags_03000940;
                    shadow &= ~mask;
                    g_control_flags_03000940 = shadow;
                }
            }
            work->positioned_task = PollAndReleaseProjectedEffect(work->positioned_task);
            if (work->positioned_task == 0)
                descriptor->phase++;
        }
        break;
    case VARIANT_EFFECT_WAIT_EFFECT_TASK:
        work->effect_task = PollAndReleaseEffectTask(work->effect_task);
        if (work->effect_task == 0)
            descriptor->phase = VARIANT_EFFECT_COMPLETE;
        break;
    }
    return 0;
}
