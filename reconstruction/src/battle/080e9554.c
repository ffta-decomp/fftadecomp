/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080E9554.c
 * Original SHA-256: d883e7cf22797a6320261468ca55982db2c491b60d76c291ce8e6af75ada219e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Target: complete [0x080E9554, 0x080E97F4), 672 bytes.
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    void *owner_object;
    u8 unknown_08[12];
    s16 definition_id;
} PreservedEffectEvent;

typedef struct {
    u8 projection_variant;
    u8 uses_direct_actor;
    u8 unknown_02[2];
    s16 x;
    s16 y;
    void *actor;
    u8 positioned_output_storage[4];
    void *positioned_task;
    void *definition_resource;
    void *first_palette_task;
    void *second_palette_task;
    void *auxiliary_task;
    void *definition_record;
    void *stage_task;
    u16 saved_palette_row[16];
    u16 saved_secondary_palette_row[16];
    void *saved_tiles;
} PreservedEffectWork;

extern u16 gPreservedEffectPaletteRow[] __asm__("data_03003980");
extern u8 gPreservedEffectTileRegion[] __asm__("data_06005800");
extern const u8 gPreservedEffectPaletteDefinition[] __asm__("data_088EA1F4");
extern const u8 gPreservedEffectResourceDefinition[] __asm__("data_088ED5BC");
extern const u8 gPreservedEffectPositionedDefinition[] __asm__("data_083985A8");
extern const u8 gPreservedEffectStageDefinition[] __asm__("data_083985C0");
extern const u8 gPreservedEffectFirstPaletteDefinition[] __asm__("data_08949374");
extern const u8 gPreservedEffectSecondPaletteDefinition[] __asm__("data_08949F18");
extern const u8 gPreservedEffectAuxiliaryDefinition[] __asm__("data_0894D69C");

extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");
extern void CopyDefinitionPaletteRows(const void *resource, u8 first, u8 second,
                          u8 third, u8 fourth) __asm__("func_080D45D0");
extern void *AllocateCurrentSceneResource(u32 size) __asm__("func_0800A654");
extern void ReleaseCurrentSceneResource(void *pointer) __asm__("func_0800A668");
extern void *NextManagedTaskTransferRequest(void) __asm__("func_080D3AF8");
extern void QueueDmaCopy16(void *record, const void *source,
                          void *destination, u16 count) __asm__("func_08000A98");
extern void QueryRecordPositionBoundary(void *definition_record) __asm__("func_080D8CD4");
extern void ClearManagedEffectDisplayLayers(void) __asm__("func_080D38B4");
extern u8 ReadDefinitionRuntimeReadiness(void) __asm__("func_0801BDB0");
extern void *GetDefinitionTargetRecord(void *definition_record, u8 index) __asm__("func_080DD4A4");
extern void *ProjectActorAndApplyValue(void *source, s16 *x, s16 *y, s16 *z, s16 offset) __asm__("func_080DD760");
extern void ProjectDefinitionRecordPosition(void *owner_object, s16 *x, s16 *y) __asm__("func_080DBDC8");
extern void ConfigureDefinitionResourceCoordinates(u8 index, u8 type, u16 flags, s16 x, s16 y) __asm__("func_080D49FC");
extern void SetDefinitionResourceRecordFlag0001(u32 index, u32 value) __asm__("func_0800BC4C");
extern void *CreateDefinitionResource(u8 index, const void *resource, u16 size, u8 type) __asm__("func_080D4B64");
extern void SetDefinitionResourceFlag0100(void *definition_resource, u8 enabled) __asm__("func_0800BDA4");
extern u16 GetDisplayShadowHighBitMask(u8 index) __asm__("func_080035A8");
extern void *CreatePositionedDefinitionTask(s16 x, s16 y, s16 z, u8 mode, u16 count,
                           void *positioned_output_storage, const void *resource, void *parent) __asm__("func_080D6098");
extern void *CreateDefinitionPaletteTask(const void *resource, void *parent) __asm__("func_080D4704");
extern void SetDefinitionPaletteTaskRow(void *task, u16 value) __asm__("func_080D47DC");
extern void *CreateDefinitionAuxiliaryTask(const void *resource, void *parent) __asm__("func_080D3E9C");
extern void *CreateDefinitionStageTask(const void *resource, u8 count, u16 flags,
                           u16 delay, void *parent) __asm__("func_080DFD8C");
extern void *PollAndReleaseDefinitionTask(void *task) __asm__("func_080D3F08");
extern void *PollAndReleaseDefinitionPaletteTask(void *task) __asm__("func_080D4774");
extern void *PollAndReleaseProjectedEffect(void *task) __asm__("func_080D6134");
extern void func_080D4D14(void *definition_resource, u32 flags);

/* Saved rows retain their original halfword-bank stride; transfer counts are
 * halfwords. The four-byte positioned OUT storage and unpolled stage handle
 * remain as supplied by the original task protocol. */
enum {
    PRESERVED_EFFECT_SAVE_RESOURCES = 0,
    PRESERVED_EFFECT_CLEAR_DISPLAY = 1,
    PRESERVED_EFFECT_COMPLETE = 2,
    PRESERVED_EFFECT_CREATE_CHILDREN = 0x100,
    PRESERVED_EFFECT_POLL_AND_RESTORE_TILES = 0x101,
    PRESERVED_EFFECT_RESTORE_PALETTES = 0x102
};

u32 StepPaletteAndTilePreservingEffect(void *, PreservedEffectEvent *,
    PreservedEffectWork *) __asm__("func_080E9554");

u32 StepPaletteAndTilePreservingEffect(void *task, PreservedEffectEvent *descriptor,
                  PreservedEffectWork *payload)
{
    switch (descriptor->phase) {
    case PRESERVED_EFFECT_SAVE_RESOURCES: {
        u16 fill;
        u16 *fill_source;

        payload->projection_variant = 0;
        payload->uses_direct_actor = 0;
        if (descriptor->definition_id == 0x61) {
            payload->projection_variant = 1;
        } else if (descriptor->definition_id == 0x18C) {
            payload->projection_variant = 2;
            payload->uses_direct_actor = 1;
        }
        if (payload->uses_direct_actor == 0)
            payload->definition_record = descriptor->owner_object;
        else
            payload->actor = descriptor->owner_object;
        BiosCpuSet(gPreservedEffectPaletteRow, payload->saved_palette_row, 16);
        BiosCpuSet(gPreservedEffectPaletteRow + 0x100, payload->saved_secondary_palette_row, 16);
        /* Keep the original local u16 fill source and fixed-source CpuSet control. */
        fill_source = &fill;
        *fill_source = 0;
        BiosCpuSet(fill_source, gPreservedEffectPaletteRow, 0x01000010);
        CopyDefinitionPaletteRows(gPreservedEffectPaletteDefinition, 9, 1, 0, 1);
        payload->saved_tiles = AllocateCurrentSceneResource(0x800);
        QueueDmaCopy16(NextManagedTaskTransferRequest(), gPreservedEffectTileRegion, payload->saved_tiles, 0x400);
        if (payload->uses_direct_actor == 0)
            QueryRecordPositionBoundary(payload->definition_record);
        break;
    }
    case PRESERVED_EFFECT_CLEAR_DISPLAY:
        ClearManagedEffectDisplayLayers();
        break;
    case PRESERVED_EFFECT_CREATE_CHILDREN:
        if (ReadDefinitionRuntimeReadiness() != 0)
            break;
        if (payload->uses_direct_actor == 0) {
            void *source = GetDefinitionTargetRecord(payload->definition_record, 0);

            if (payload->projection_variant == 0)
                payload->actor = ProjectActorAndApplyValue(source, &payload->x,
                    &payload->y, 0, -2);
            else
                payload->actor = ProjectActorAndApplyValue(source, &payload->x,
                    &payload->y, 0, -1);
        } else
            ProjectDefinitionRecordPosition(payload->actor, &payload->x, &payload->y);
        ConfigureDefinitionResourceCoordinates(0, 2, 0, payload->x, (s16)(payload->y - 8));
        SetDefinitionResourceRecordFlag0001(0, 1);
        payload->definition_resource = CreateDefinitionResource(0, gPreservedEffectResourceDefinition, 0x240, 9);
        SetDefinitionResourceFlag0100(payload->definition_resource, 1);
        g_control_flags_03000940.display |= GetDisplayShadowHighBitMask(2);
        payload->positioned_task = CreatePositionedDefinitionTask(payload->x, payload->y, 0, 1,
            1, payload->positioned_output_storage, gPreservedEffectPositionedDefinition, task);
        payload->first_palette_task = CreateDefinitionPaletteTask(gPreservedEffectFirstPaletteDefinition, task);
        payload->second_palette_task = CreateDefinitionPaletteTask(gPreservedEffectSecondPaletteDefinition, task);
        SetDefinitionPaletteTaskRow(payload->first_palette_task, 9);
        payload->auxiliary_task = CreateDefinitionAuxiliaryTask(gPreservedEffectAuxiliaryDefinition, task);
        if (payload->uses_direct_actor == 0)
            payload->stage_task = CreateDefinitionStageTask(gPreservedEffectStageDefinition, 1, 4, 0, task);
        descriptor->phase++;
        break;
    case PRESERVED_EFFECT_POLL_AND_RESTORE_TILES:
        payload->auxiliary_task = PollAndReleaseDefinitionTask(payload->auxiliary_task);
        if (payload->auxiliary_task != 0)
            break;
        payload->first_palette_task = PollAndReleaseDefinitionPaletteTask(payload->first_palette_task);
        if (payload->first_palette_task != 0)
            break;
        payload->second_palette_task = PollAndReleaseDefinitionPaletteTask(payload->second_palette_task);
        if (payload->second_palette_task != 0)
            break;
        g_control_flags_03000940.display &= ~GetDisplayShadowHighBitMask(2);
        payload->positioned_task = PollAndReleaseProjectedEffect(payload->positioned_task);
        if (payload->positioned_task != 0)
            break;
        func_080D4D14(payload->definition_resource, 0);
        payload->definition_resource = 0;
        QueueDmaCopy16(NextManagedTaskTransferRequest(), payload->saved_tiles, gPreservedEffectTileRegion, 0x400);
        descriptor->phase++;
        break;
    case PRESERVED_EFFECT_RESTORE_PALETTES:
        BiosCpuSet(payload->saved_palette_row, gPreservedEffectPaletteRow, 16);
        BiosCpuSet(payload->saved_secondary_palette_row, gPreservedEffectPaletteRow + 0x100, 16);
        ReleaseCurrentSceneResource(payload->saved_tiles);
        payload->saved_tiles = 0;
        descriptor->phase = PRESERVED_EFFECT_COMPLETE;
        break;
    }
    return 0;
}
