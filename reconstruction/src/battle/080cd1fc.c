#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CD1FC.c; SHA256 a8af8d277951e8f028e170f3a1a9f22566bfe3f7afbac8b3ace476267b19dc26; upstream contributors; original notices retained; no additional license grant inferred. */
#include "items/property_access.h"

typedef struct ItemAbilityGrantPair {
    u8 source_job;
    u8 ability_index;
} __attribute__((packed)) ItemAbilityGrantPair;

typedef struct ItemAbilityGrantSet {
    u8 count;
    u8 unknown_01;
    ItemAbilityGrantPair grants[9];
} ItemAbilityGrantSet;

typedef struct EquippedAbilityGrantUnitView {
    u8 unknown_00[7];
    u8 job_id;
    u8 unknown_08[0x22];
    u16 equipment[5];
} EquippedAbilityGrantUnitView;

extern const ItemAbilityGrantSet gItemAbilityGrantSets[] __asm__("g_table_08520080");

s32 ReadUnitField(const void *object, u32 selector) __asm__("func_080C7EA4");
s32 GetItemProperty(u16 entry, u8 selector) __asm__("func_080CA7A4");

/* Complete target: [0x080CD1FC, 0x080CD2C4), 200 bytes, including the table literal. */
u8 UnitHasEquippedAbilityGrant(const EquippedAbilityGrantUnitView *data, u8 ability_index) __asm__("func_080CD1FC");
u8 UnitHasEquippedAbilityGrant(const EquippedAbilityGrantUnitView *data, u8 ability_index)
{
    u8 alternate = 0;
    s32 passes = 1;
    s32 slot;
    s32 index;

    if (ReadUnitField(data, 3) == 4) {
        if (ability_index == 0x1A) {
            passes = 2;
            alternate = 0x21;
        } else if (ability_index == 0x21) {
            passes = 2;
            alternate = 0x1A;
        }
    }

    while (--passes != -1) {
        for (slot = 0; slot < 5; slot++) {
            if (data->equipment[slot] != 0) {
                const ItemAbilityGrantSet *effects =
                    &gItemAbilityGrantSets[GetItemProperty(data->equipment[slot], ITEM_PROPERTY_ABILITY_SET_ID)];

                for (index = 0; index < effects->count; index++) {
                    u8 source_job = effects->grants[index].source_job;

                    if (source_job != 0 && source_job == data->job_id &&
                        effects->grants[index].ability_index == ability_index)
                        return 1;
                }
            }
        }
        ability_index = alternate;
    }
    return 0;
}
