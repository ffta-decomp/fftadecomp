/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CAF78.c
 * Original SHA-256: 21cfe9c890ba704ea0ea4c8121f00a847085216042ec06c3657f4494be6edf21
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"
#include "items/property_access.h"

typedef struct {
    u8 job_id;
    u8 ability_index;
} __attribute__((packed)) ItemAbilityPair;

typedef struct ItemAbilitySet {
    u8 count;
    u8 unknown01;
    ItemAbilityPair pairs[9];
} ItemAbilitySet;

typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
} FlaggedObject;

typedef struct {
    u8 unknown_00[6];
    u8 selected[3];
    u8 default_value;
    u8 unknown_0A[2];
    u8 ability_progress[0];
} ActionState;

typedef struct {
    u8 unknown_00[6];
    u8 ability_list_id;
    u8 job_id;
    u8 unknown_08[0x22];
    u16 equipment[5];
    ActionState actions;
} EntryObject;

extern const ItemAbilitySet g_table_08520080[];

s32 GetItemProperty(u16 item_id, u8 selector) __asm__("func_080CA7A4");
const u8 *GetAbilityListEntry(u8 list_id, u8 index) __asm__("func_080CD480");
u8 func_080CD1FC(const void *object, u8 index);
void func_080CD620(void *object, u8 index);
u8 func_080C8240(void *data);
u8 func_080C8260(const FlaggedObject *object);
u8 func_080C9540(u16 bitIndex);
void func_080CAB24(u16 entry, u8 increment);
void func_080CCF44(void *object, u16 entry);

/* Complete target: [0x080CAF78, 0x080CB0D6), 350 bytes. */
void ReplaceUnitEquipmentSlot(EntryObject *data, u16 entry, u8 slot)
    __asm__("func_080CAF78");

void ReplaceUnitEquipmentSlot(EntryObject *data, u16 entry, u8 slot)
{
    u16 old = data->equipment[slot];

    if (old != 0) {
        const ItemAbilitySet *item_abilities;
        ActionState *actions;
        s32 index;

        if (entry == old)
            return;
        item_abilities = &g_table_08520080[ReadItemAbilitySetId(old)];
        actions = &data->actions;
        data->equipment[slot] = 0;
        for (index = 0; index < item_abilities->count; index++) {
            u8 job_id = item_abilities->pairs[index].job_id;

            if (job_id != 0) {
                if (job_id == data->job_id) {
                    u8 ability_index = item_abilities->pairs[index].ability_index;
                    u8 progress = data->actions.ability_progress[ability_index] & 0x7F;

                    if (progress < GetAbilityListEntry(data->ability_list_id, ability_index)[7] &&
                        !func_080CD1FC(data, ability_index)) {
                        if (actions->selected[2] == ability_index)
                            actions->selected[2] = 0;
                        else if (actions->selected[1] == ability_index)
                            actions->selected[1] = 0;
                        else if (actions->selected[0] == ability_index)
                            actions->selected[0] = 0;
                        actions->ability_progress[ability_index] &= 0x7F;
                        func_080CD620(data, ability_index);
                    }
                } else if (job_id == 0xFF && ReadItemEquipmentCategory(old) == 0x1B) {
                    actions->default_value = 0;
                }
            }
        }
    }
    if (!func_080C8240(data) &&
        !func_080C8260((const FlaggedObject *)data) &&
        !func_080C9540(0x3E)) {
        if (old != 0)
            func_080CAB24(old, 0);
        if (entry != 0)
            func_080CAB24(entry, 1);
    }
    data->equipment[slot] = entry;
    func_080CCF44(data, entry);
}
