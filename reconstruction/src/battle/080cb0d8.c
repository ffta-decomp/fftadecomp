/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080CB0D8.c
 * Original SHA-256: d9f4111127d9e39f7ad696236bfe65396cadc2eb017b67ac9216b956b8077e02
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"
#include "items/property_access.h"

typedef struct {
    u8 unknown_00[6];
    u8 selected[3];
    u8 special_ability;
    u8 unknown_0A[2];
    u8 progress[0];
} EquipmentAbilityStateView;

typedef struct {
    u8 unknown_00[6];
    u8 ability_list_index;
    u8 job_id;
    u8 unknown_08[0x22];
    u16 equipment[5];
    EquipmentAbilityStateView abilities;
} EquipmentAbilityUnitView;

typedef u8 EquippedAbilitySourcePair[2];

typedef struct {
    u8 count;
    u8 unknown_01;
    EquippedAbilitySourcePair entries[9];
} EquippedAbilitySourceSet;

typedef struct {
    u8 unknown_00[7];
    u8 required_points;
} AbilityRequirementView;

extern const EquippedAbilitySourceSet gEquippedAbilitySourceSets[] __asm__("g_table_08520080");
extern u32 GetItemProperty(u16 item, u32 field) __asm__("func_080CA7A4");
extern AbilityRequirementView *GetAbilityListEntry(u8 ability_list_index, u8 ability) __asm__("func_080CD480");
extern u8 UnitHasEquippedAbilityGrant(EquipmentAbilityUnitView *unit, u8 ability) __asm__("func_080CD1FC");
extern void SyncPairedAbilityState(EquipmentAbilityUnitView *unit, u8 ability) __asm__("func_080CD620");
extern void ApplyItemAbilityFlags(EquipmentAbilityUnitView *unit, u16 item) __asm__("func_080CCF44");

void ReplaceUnitEquipmentAndRefreshAbilityState(EquipmentAbilityUnitView *unit, u16 item, u8 slot) __asm__("func_080CB0D8");
void ReplaceUnitEquipmentAndRefreshAbilityState(EquipmentAbilityUnitView *unit, u16 item, u8 slot)
{
    u16 old_item = unit->equipment[slot];

    if (old_item) {
        const EquippedAbilitySourceSet *item_abilities;
        EquipmentAbilityStateView *abilities;
        s32 i;

        if (item == old_item)
            return;
        item_abilities = &gEquippedAbilitySourceSets[GetItemProperty(old_item, ITEM_PROPERTY_ABILITY_SET_ID)];
        abilities = &unit->abilities;
        unit->equipment[slot] = 0;
        for (i = 0; i < item_abilities->count; i++) {
            u8 job_id = item_abilities->entries[i][0];

            if (job_id) {
                if (job_id == unit->job_id) {
                    u8 ability = item_abilities->entries[i][1];
                    u8 progress = unit->abilities.progress[ability] & 0x7F;

                    if (progress < GetAbilityListEntry(unit->ability_list_index, ability)->required_points) {
                        if (!UnitHasEquippedAbilityGrant(unit, ability)) {
                            if (abilities->selected[2] == ability)
                                abilities->selected[2] = 0;
                            else if (abilities->selected[1] == ability)
                                abilities->selected[1] = 0;
                            else if (abilities->selected[0] == ability)
                                abilities->selected[0] = 0;
                            abilities->progress[ability] &= 0x7F;
                            SyncPairedAbilityState(unit, ability);
                        }
                    }
                } else if (job_id == 0xFF) {
                    if (GetItemProperty(old_item, ITEM_PROPERTY_EQUIPMENT_CATEGORY) == 0x1B)
                        abilities->special_ability = 0;
                }
            }
        }
    }
    unit->equipment[slot] = item;
    ApplyItemAbilityFlags(unit, item);
}
