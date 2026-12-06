/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08124710.c
 * Original SHA-256: 106f6b4b9a380cdaedb38ee8b3f86a9fc827840336fbef566a8076fc83c36410
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[4];
    u8 category;
    u8 unknown_05[2];
    u8 kind;
    u8 unknown_08[0xF0];
    u8 facing;
} SceneRecord;

typedef struct {
    SceneRecord *record;
} SceneObject;

void ConfigureBattleActorAction(SceneObject *object, u16 action, s8 facing, u16 option) __asm__("func_0809836C");
void SetActorPrimarySequenceCursor(SceneObject *object, u32 cursor) __asm__("func_0809A530");
void UpdateBattlePendingHandleFlags(void *object, u32 clear, u32 set) __asm__("func_0809A570");

void UpdateSceneActorFacingAndHandleFlags(SceneObject *object, u8 update, u8 facing) __asm__("func_08124710");
void UpdateSceneActorFacingAndHandleFlags(SceneObject *object, u8 update, u8 facing)
{
    SceneRecord *record = object->record;

    if (record->kind == 0x31 || record->kind == 0x32 ||
        record->kind == 0x45 || record->kind == 0x46 ||
        record->kind == 0x47 || record->category == 0x1E ||
        record->category == 0x39 || record->category == 0x3A ||
        record->category == 0x3B || record->category == 0x3C ||
        record->category == 0x3D || record->category == 0x3E ||
        record->category == 0x3F) {
        if (update) {
            ConfigureBattleActorAction(object, 0, (s8)facing, 0);
            object->record->facing = facing;
        }
        UpdateBattlePendingHandleFlags(object, 0, 2);
    } else {
        if (update) {
            ConfigureBattleActorAction(object, 0, (s8)facing, 0);
            object->record->facing = facing;
        }
        SetActorPrimarySequenceCursor(object, 1);
        UpdateBattlePendingHandleFlags(object, 0, 0x100);
    }
}
