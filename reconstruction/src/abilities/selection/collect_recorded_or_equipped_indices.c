/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080CD0EC/080CD0EC.c
 * Source SHA256 b503731f68bb9a036f2252e4d9c2c23e343b7b3fe1f554115aa4f51336b9c2ca
 * Original operations retained; semantic names follow the item/ability layouts.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"
#include "items/property_access.h"

// Complete [0x080CD0EC, 0x080CD1FA): 270 bytes, including the three-word
// literal pool (g_table_0851BA84, g_callbacks_0836D4B8, g_table_08520080).

typedef struct ItemAbilityPair {
    u8 job_id;
    u8 ability_index;
} __attribute__((packed)) ItemAbilityPair;

typedef struct ItemAbilitySet {
    u8 count;
    u8 unknown_01;
    ItemAbilityPair pairs[9];
} ItemAbilitySet;

typedef struct AbilityTypeView {
    u8 unknown_00[6];
    u8 ability_type;
    u8 unknown_07;
} AbilityTypeView;

typedef struct UnitAbilitySelectionView {
    u8 unknown_00[7];
    u8 job_id;
    u8 unknown_08[0x22];
    u16 equipment[5];
    u8 ability_count;
    u8 unknown_35[0xB];
    u8 ability_progress[0];
} UnitAbilitySelectionView;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern const AbilityTypeView *const g_table_0851BA84[];
extern const BufferInitializer g_callbacks_0836D4B8[];
extern const ItemAbilitySet g_table_08520080[];

extern s32 ReadUnitField(const void *unit, u32 selector) __asm__("func_080C7EA4");
extern s32 GetItemProperty(u16 item_id, u8 selector) __asm__("func_080CA7A4");

/* This variant accepts any nonzero progress byte, not just bit 0x80. */
u8 CollectRecordedOrEquippedAbilityIndicesByType(UnitAbilitySelectionView *owner, u8 *out, u8 ability_type)
    __asm__("CoreGlobal36_000CD0EC");

u8 CollectRecordedOrEquippedAbilityIndicesByType(UnitAbilitySelectionView *owner, u8 *out, u8 ability_type)
{
    u8 found[0x20];
    u8 *cursor = out;
    const AbilityTypeView *entry = g_table_0851BA84[ReadUnitField(owner, 3)];
    const ItemAbilitySet *item_abilities;
    s32 count;
    s32 i;
    s32 j;

    entry++;
    g_callbacks_0836D4B8[0](found, 0x20);
    count = 0;

    for (i = 0; i < 5; i++) {
        if (owner->equipment[i] == 0)
            continue;
        item_abilities = &g_table_08520080[ReadItemAbilitySetId(owner->equipment[i])];
        for (j = 0; j < item_abilities->count; j++) {
            if (item_abilities->pairs[j].job_id != 0
                && item_abilities->pairs[j].job_id == owner->job_id)
                found[count++] = item_abilities->pairs[j].ability_index;
        }
    }

    for (i = 1; i < owner->ability_count; i++, entry++) {
        if (entry->ability_type != ability_type)
            continue;
        if (owner->ability_progress[i]) {
            *cursor++ = i;
        } else {
            for (j = 0; j < count; j++) {
                if (found[j] == i)
                    *cursor++ = i;
            }
        }
    }

    return cursor - out;
}
