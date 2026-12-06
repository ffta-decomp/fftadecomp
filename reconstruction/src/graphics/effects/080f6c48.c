#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/080F6C48/080F6C48.c; original notices retained, no additional license grant. */
#include "graphics/effect_script_tasks.h"

// Target: complete [0x080F6C48, 0x080F6E74), 556 bytes.

typedef struct VariantPairEffectDescriptorView {
    u16 phase;
    u16 unknown_02;
    void *actor;
    u8 unknown_08[12];
    u16 side;
    u16 flags;
    u16 variant;
} VariantPairEffectDescriptorView;

typedef struct VariantPairEffectPayloadView {
    u8 flags;
    s8 side;
    u8 variant;
    u8 unknown_03[3];
    s16 x;
    s16 y;
    s16 z;
    void *actor;
    void *position;
    void *objects[2];
    void *resource;
    void *animation;
    void *record;
} VariantPairEffectPayloadView;

typedef struct {
    u8 unknown_00[20];
} VariantPairScriptEntryView;

struct VariantPairObjectResourceView;

/* The option table feeds object byte +0x28, not a proven palette field.
 * Keep the five table copies and both pointer arrays as distinct objects. */
enum {
    PAIR_EFFECT_OBJECT_COUNT = 2,
    PAIR_EFFECT_SIDE_COUNT = 4,
    PAIR_EFFECT_PHASE_SPAWN = 0x100,
    PAIR_EFFECT_PHASE_POLL = 0x101,
    PAIR_EFFECT_FINISH_PHASE = 2,
    PAIR_EFFECT_FLAG15_Y_OFFSET = 16,
    PAIR_EFFECT_OBJECT_PARAMETER = 0x392,
    PAIR_EFFECT_OBJECT_MODE = 6,
    PAIR_EFFECT_OPTION_BIT = 1,
    PAIR_EFFECT_SCRIPT_KIND = 12,
    PAIR_EFFECT_SCRIPT_DELAY = 26,
    PAIR_EFFECT_FALLBACK_WAIT = 26,
    PAIR_EFFECT_SCRIPT_OPTIONS_A = 4,
    PAIR_EFFECT_SCRIPT_OPTIONS_B = 2,
    PAIR_EFFECT_STAGE_OPTIONS_A = 16,
    PAIR_EFFECT_STAGE_OPTIONS_B = 8,
    PAIR_EFFECT_STAGE_FIXED_FLAG = 4
};

extern const s8 PairObjectIndexTableA[4] __asm__("data_08149D2C");
extern const s8 PairObjectIndexTableB[4] __asm__("data_08149D30");
extern const s8 PairObjectOptionValues[4] __asm__("data_08149D34");
extern const s8 PairObjectSecondarySettingTable[4] __asm__("data_08149D38");
extern const struct VariantPairObjectResourceView PairObjectDefinitionResource __asm__("data_085000D8");
extern const u8 PairPaletteSequence0[] __asm__("data_08949DD8");
extern const u8 PairPaletteSequence1[] __asm__("data_0894848C");
extern const VariantPairScriptEntryView PairEffectScriptEntries[] __asm__("data_0839BA28");
extern const u8 PairEffectStageSequence[] __asm__("data_0839BA60");

extern void *CopyPairEffectTableBytes(void *destination, const void *source, u32 bytes) __asm__("func_081443FC");
extern void *ResolvePairEffectPositionSignedOutputsView(void *, s16 *, s16 *, s16 *) __asm__("func_080DD748");
extern u8 ReadPairEffectPositionFlag15ByteView(void *) __asm__("func_080DD73C");
extern void RequestPairEffectCameraAdjustmentVoidView(void *) __asm__("func_080DB838");
extern void *CreatePairObjectPointerResultView(const struct VariantPairObjectResourceView *, u16, s16, s16,
                           s16, u16, u8) __asm__("func_080D5E80");
extern void SetPairObjectOptionByte(void *, u8) __asm__("func_08011118");
extern void SetPairObjectDetachedVoidView(void *, u8) __asm__("func_08010884");
extern void SetPairObjectSortKeyNarrowView(void *, s8) __asm__("func_08011058");
extern void *CreatePairPaletteTaskVoidParentView(const void *, void *) __asm__("func_080D4704");
extern void *PollAndReleasePairPaletteTask(void *) __asm__("func_080D4774");
extern void *CreatePairStageTaskVoidParentView(const void *, u8, u16, u16, void *) __asm__("func_080DFD8C");
extern u8 PollAndReleasePairObjectsByteResultView(void **, u16) __asm__("func_080D5F24");
extern void *PollAndReleasePairScriptTask(void *) __asm__("func_080DBA5C");

u32 RunVariantObjectPairEffectTask(void *task, VariantPairEffectDescriptorView *descriptor,
                  VariantPairEffectPayloadView *payload) __asm__("func_080F6C48");

u32 RunVariantObjectPairEffectTask(void *task, VariantPairEffectDescriptorView *descriptor,
                  VariantPairEffectPayloadView *payload)
{
    s8 first_a[PAIR_EFFECT_SIDE_COUNT];
    s8 first_b[PAIR_EFFECT_SIDE_COUNT];
    u8 option_values[PAIR_EFFECT_SIDE_COUNT];
    s8 second_a[PAIR_EFFECT_SIDE_COUNT];
    s8 second_b[PAIR_EFFECT_SIDE_COUNT];
    s8 *first[PAIR_EFFECT_OBJECT_COUNT];
    s8 *second[PAIR_EFFECT_OBJECT_COUNT];
    u8 i;
    u8 mode;
    u8 bits;

    switch (descriptor->phase) {
    case 0:
        payload->side = descriptor->side;
        payload->flags = descriptor->flags;
        payload->variant = descriptor->variant;
        payload->actor = descriptor->actor;
        payload->position = ResolvePairEffectPositionSignedOutputsView(payload->actor, &payload->x,
                                          &payload->y, &payload->z);
        if (ReadPairEffectPositionFlag15ByteView(payload->position))
            payload->y += PAIR_EFFECT_FLAG15_Y_OFFSET;
        RequestPairEffectCameraAdjustmentVoidView(payload->position);
        break;
    case 1:
        break;
    case PAIR_EFFECT_PHASE_SPAWN:
        CopyPairEffectTableBytes(first_a, PairObjectIndexTableA, sizeof(first_a));
        CopyPairEffectTableBytes(first_b, PairObjectIndexTableB, sizeof(first_b));
        first[0] = first_a;
        first[1] = first_b;
        CopyPairEffectTableBytes(option_values, PairObjectOptionValues, sizeof(option_values));
        CopyPairEffectTableBytes(second_a, PairObjectSecondarySettingTable, sizeof(second_a));
        CopyPairEffectTableBytes(second_b, PairObjectIndexTableA, sizeof(second_b));
        second[0] = second_a;
        second[1] = second_b;
        for (i = 0; i < PAIR_EFFECT_OBJECT_COUNT; i++) {
            if (first[i][payload->side] == -1)
                continue;
            payload->objects[i] = CreatePairObjectPointerResultView(&PairObjectDefinitionResource, first[i][payload->side],
                payload->x, payload->y, payload->z, PAIR_EFFECT_OBJECT_PARAMETER, PAIR_EFFECT_OBJECT_MODE);
            SetPairObjectOptionByte(payload->objects[i], option_values[payload->side]);
            if (second[i][payload->side] == 0)
                SetPairObjectDetachedVoidView(payload->objects[i], 1);
            else
                SetPairObjectSortKeyNarrowView(payload->objects[i], second[i][payload->side]);
        }
        if (payload->variant == 0)
            payload->resource = CreatePairPaletteTaskVoidParentView(PairPaletteSequence0, task);
        else
            payload->resource = CreatePairPaletteTaskVoidParentView(PairPaletteSequence1, task);
        if (payload->flags & PAIR_EFFECT_OPTION_BIT)
            mode = PAIR_EFFECT_SCRIPT_OPTIONS_A;
        else
            mode = PAIR_EFFECT_SCRIPT_OPTIONS_B;
        payload->animation = CreateEffectScriptOrCommand21Task(payload->actor,
            &PairEffectScriptEntries[payload->variant], PAIR_EFFECT_SCRIPT_KIND, PAIR_EFFECT_SCRIPT_DELAY, mode, task, PAIR_EFFECT_FALLBACK_WAIT);
        if (payload->flags & PAIR_EFFECT_OPTION_BIT)
            bits = PAIR_EFFECT_STAGE_OPTIONS_A;
        else
            bits = PAIR_EFFECT_STAGE_OPTIONS_B;
        payload->record = CreatePairStageTaskVoidParentView(PairEffectStageSequence, 1, bits | PAIR_EFFECT_STAGE_FIXED_FLAG, 0, task);
        descriptor->phase++;
        break;
    case PAIR_EFFECT_PHASE_POLL:
        if (!PollAndReleasePairObjectsByteResultView(payload->objects, PAIR_EFFECT_OBJECT_COUNT))
            break;
        payload->resource = PollAndReleasePairPaletteTask(payload->resource);
        if (payload->resource)
            break;
        payload->animation = PollAndReleasePairScriptTask(payload->animation);
        if (!payload->animation)
            descriptor->phase = PAIR_EFFECT_FINISH_PHASE;
        break;
    }
    return 0;
}
