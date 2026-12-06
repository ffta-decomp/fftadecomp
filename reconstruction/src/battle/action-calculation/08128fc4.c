#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/08128FC4/08128FC4.c; original notices retained, no additional license grant. */

enum UnitEventEffectKind {
    UNIT_EVENT_REDUCE_UNIT_VALUE = 1,
    UNIT_EVENT_CONSUME_UNIT_TEMPLATE = 2,
    UNIT_EVENT_REMOVE_INVENTORY_ITEM = 3,
    UNIT_EVENT_REMOVE_PENDING_RECORDS = 4,
    UNIT_EVENT_REDUCE_ABILITY_PROGRESS = 5,
    UNIT_EVENT_REMOVE_EQUIPMENT = 6,
    UNIT_EVENT_RAISE_SAVE_BYTE12 = 7,
    UNIT_EVENT_REMOVE_GIL = 8,
};

enum UnitEventPhysicalConstant {
    UNIT_EVENT_EQUIPMENT_COUNT = 5,
    UNIT_EVENT_ITEM_CHOICE_CAPACITY = 6,
    UNIT_EVENT_ITEM_ICON_TAG = 0x1000,
    UNIT_EVENT_GIL_ICON_TAG = 0x2000
};

typedef struct {
    u8 count;
    u8 unknown_01[5];
    u8 selected[3];
    u8 special;
    u8 unknown_0A[2];
    u8 ability_states[0];
} UnitEventAbilityState;

typedef struct {
    u8 unknown_00[0x2A];
    u16 equipment[UNIT_EVENT_EQUIPMENT_COUNT];
    UnitEventAbilityState abilities;
} UnitEventUnitView;

typedef struct {
    u8 unknown_00;
    u8 unknown_01_0 : 4;
    u8 effect_kind : 4;
    u8 variant_index : 3;
    u8 unknown_02_3 : 5;
} __attribute__((packed)) UnitEventKey;

typedef struct {
    u8 unknown_00[8];
    UnitEventUnitView *unit;
    UnitEventKey *event_key;
    u8 unknown_10[0x3A8 - 0x10];
    u8 line[0];
} UnitEventContext;

typedef struct {
    u16 name;
    u8 unknown_02[2];
    u16 ability_id;
    u8 unknown_06;
    u8 required_points;
} UnitEventAbilityEntry;

typedef struct {
    u8 unknown_0000[0x1F64];
    u32 gil;
} UnitEventCurrencyView;

typedef void (*ClearFunction)(void *destination, u32 size);

extern UnitEventCurrencyView gUnitEventCurrency __asm__("g_state_02000000");
extern const u8 *const gUnitEventMessagePointers[] __asm__("g_table_085567F0");
extern const u8 *const gUnitEventContentNamePointers[] __asm__("g_table_08526680");
extern ClearFunction gUnitEventClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern const u8 gUnitEventReductionDivisors[] __asm__("data_083A8260");
extern const u8 gUnitEventPendingRemovalCounts[] __asm__("data_083A8264");
extern const u16 gUnitEventDefaultItemChoices[] __asm__("data_083A8268");
extern const u16 gUnitEventVariant2ItemChoices[] __asm__("data_083A8274");
extern const u16 gUnitEventVariant3ItemChoices[] __asm__("data_083A827E");

extern u32 NextRandom15(void) __asm__("func_08002804");
extern u16 WriteUnsignedNumberText(u8 *buffer, u32 value) __asm__("func_08018ABC");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *source) __asm__("func_08018C24");
extern u16 WriteNumericWidthPrefix(u8 *destination, s8 width) __asm__("func_08018CB8");
extern s32 ReadUnitField(const void *unit, u32 selector) __asm__("func_080C7EA4");
extern u8 ReadSaveByte(u16 byte_index) __asm__("func_080C95A8");
extern void WriteSaveByte(u16 byte_index, u32 value) __asm__("func_080C95C0");
extern void UpdateUnitDerivedBytes(void *object) __asm__("func_080CA2E8");
extern s32 GetItemProperty(u16 entry, u8 selector) __asm__("func_080CA7A4");
extern s32 SubtractInventoryQuantity(u16 identifier, u8 quantity) __asm__("func_080CA9E8");
extern void ReplaceUnitEquipmentSlot(UnitEventUnitView *unit, u16 entry, u8 slot) __asm__("func_080CAF78");
extern u8 GetInventoryAvailableQuantity(u32 identifier) __asm__("func_080CB2B4");
extern u8 ScanEquipmentMask81(void *object, u8 enabled) __asm__("func_080CB54C");
extern u8 CountPendingHalfwordRecords(void) __asm__("func_080CCA80");
extern u32 GetAbilityProperty(u16 ability_id, u8 selector) __asm__("func_080CCD50");
extern u8 UnitHasEquippedAbilityGrant(const UnitEventUnitView *unit, u8 value) __asm__("func_080CD1FC");
extern const UnitEventAbilityEntry *GetAbilityListEntry(u8 ability_list, u8 ability_index) __asm__("func_080CD480");
extern void SetAbilityAvailable(UnitEventUnitView *unit, u8 ability_index) __asm__("func_080CD544");
extern void SyncPairedAbilityState(UnitEventUnitView *unit, u8 ability_index) __asm__("func_080CD620");
extern void ClearMatchingAbilitySlot(UnitEventUnitView *unit, u8 value) __asm__("func_080CD654");
extern void *AllocateSceneTaskBytes(u32 size) __asm__("func_08121B64");
extern void ReleaseSceneTaskAllocation(u8 *object) __asm__("func_08121B78");
extern u8 ApplyUnitValueReduction(UnitEventContext *state, u8 stat_selection) __asm__("func_08128C3C");
extern void RemoveRandomPendingRecords(u8 count) __asm__("func_08128E40");
extern const u8 *ConsumeSelectedUnitTemplateRecord(u8 mode) __asm__("func_08128EE0");

/* Draws one of the unit's abilities that holds AP (ability index 1 up), or 0 when none
 * does.  The ROM spills the draw to [sp, #0x10] and moves it into r5 only
 * after the list is freed (0x081291E4): it is a value returned into the
 * caller, which keeps the ability in its own register. */
static inline u8 PickAbilityWithProgress(UnitEventUnitView *unit)
{
    UnitEventAbilityState *abilities = &unit->abilities;
    u8 *eligible_indices;
    u8 selected;
    s32 n;
    s32 i;

    eligible_indices = AllocateSceneTaskBytes(abilities->count);
    gUnitEventClearCallbacks[0](eligible_indices, abilities->count);
    selected = 0;
    for (i = 1, n = 0; i < abilities->count; i++) {
        if (abilities->ability_states[i] & 0x7F)
            eligible_indices[n++] = i;
    }
    if (n != 0)
        selected = eligible_indices[(s16)NextRandom15() % n];
    ReleaseSceneTaskAllocation(eligible_indices);
    return selected;
}

/* Clears one selected equipment slot, or every slot when item is zero,
 * then subtracts the corresponding inventory quantity. The native argument
 * enters a fresh register at 0x08129330; these walks keep their original
 * slot lifetimes. Equipment inspection and derived-byte refresh remain in
 * their original order. */
static inline void RemoveEquipmentForUnitEvent(UnitEventUnitView *unit, u16 item)
{
    s32 slot;
    s32 found;

    if (item != 0) {
        for (slot = 0, found = -1; slot < 5; slot++) {
            if (unit->equipment[slot] == item) {
                found = slot;
                break;
            }
        }
        ReplaceUnitEquipmentSlot(unit, 0, found);
        SubtractInventoryQuantity(item, 1);
        ScanEquipmentMask81(unit, 1);
    } else {
        for (slot = 0; slot < 5; slot++) {
            item = unit->equipment[slot];
            if (item != 0) {
                ReplaceUnitEquipmentSlot(unit, 0, slot);
                SubtractInventoryQuantity(item, 1);
            }
        }
        ScanEquipmentMask81(unit, 1);
    }
    UpdateUnitDerivedBytes(unit);
}

/* Complete [0x08128FC4, 0x0812949C): 1240 bytes, 486 instructions.
 * Applies one event effect to the unit, selected by the event_key's effect_kind, and writes
 * its message at state->line.  Returns 0, an item number tagged 0x1000 (the
 * caller draws its icon) or 0x2000 (gil). */
u16 ApplyUnitEventEffectAndWriteMessage(UnitEventContext *state) __asm__("func_08128FC4");
u16 ApplyUnitEventEffectAndWriteMessage(UnitEventContext *state)
{
    UnitEventUnitView *unit = state->unit;
    u16 result = 0;
    u8 variant_index = state->event_key->variant_index;
    u8 *line = state->line;
    const u8 *text;

    switch (state->event_key->effect_kind) {
    case UNIT_EVENT_REDUCE_UNIT_VALUE: {
        u8 stat = (s16)NextRandom15() % 7;

        line += CopyEncodedTextToBuffer(line, gUnitEventMessagePointers[stat + 0x2D5]);
        line += WriteNumericWidthPrefix(line, 5);
        *line++ = 0x81;
        *line++ = 0x0E;
        WriteUnsignedNumberText(line, ApplyUnitValueReduction(state, stat));
        break;
    }
    case UNIT_EVENT_CONSUME_UNIT_TEMPLATE:
        CopyEncodedTextToBuffer(line, ConsumeSelectedUnitTemplateRecord(variant_index));
        break;
    case UNIT_EVENT_REMOVE_INVENTORY_ITEM: {
        const u16 *items;
        s32 count;
        u16 available[UNIT_EVENT_ITEM_CHOICE_CAPACITY];
        s32 n;
        s32 i;
        u16 item;

        if (variant_index == 2) {
            count = 5;
            items = gUnitEventVariant2ItemChoices;
        } else if (variant_index == 3) {
            items = gUnitEventVariant3ItemChoices;
            count = 3;
        } else {
            items = gUnitEventDefaultItemChoices;
            count = 6;
        }
        for (i = 0, n = 0; i < count; i++) {
            if (GetInventoryAvailableQuantity(items[i]))
                available[n++] = items[i];
        }
        if (n == 0) {
            text = gUnitEventMessagePointers[737];
        } else {
            item = available[(s16)NextRandom15() % n];
            text = gUnitEventContentNamePointers[GetItemProperty(item, 0)];
            SubtractInventoryQuantity(item, 99);
            result = item | UNIT_EVENT_ITEM_ICON_TAG;
        }
        CopyEncodedTextToBuffer(line, text);
        break;
    }
    case UNIT_EVENT_REMOVE_PENDING_RECORDS:
        if (CountPendingHalfwordRecords() == 0) {
            text = gUnitEventMessagePointers[737];
        } else {
            RemoveRandomPendingRecords(gUnitEventPendingRemovalCounts[variant_index]);
            text = gUnitEventMessagePointers[variant_index + 0x2E2];
        }
        CopyEncodedTextToBuffer(line, text);
        break;
    case UNIT_EVENT_REDUCE_ABILITY_PROGRESS: {
        u8 ability = PickAbilityWithProgress(unit);

        if (ability == 0) {
            text = gUnitEventMessagePointers[742];
        } else {
            const UnitEventAbilityEntry *info =
                GetAbilityListEntry(ReadUnitField(unit, 3), ability);
            u8 remaining_ap;

            text = gUnitEventMessagePointers[info->name];
            if (variant_index == 0) {
                remaining_ap = unit->abilities.ability_states[ability] & 0x7F;
                if (remaining_ap < info->required_points / 2) {
                    if (remaining_ap & 1)
                        remaining_ap++;
                    remaining_ap /= 2;
                } else {
                    remaining_ap = info->required_points / 2;
                }
            } else {
                remaining_ap = 0;
            }
            if (GetAbilityProperty(info->ability_id, 0x16))
                remaining_ap = 0;
            unit->abilities.ability_states[ability] = remaining_ap;
            if (UnitHasEquippedAbilityGrant(unit, ability)) {
                SetAbilityAvailable(unit, ability);
            } else {
                ClearMatchingAbilitySlot(unit, ability);
                ScanEquipmentMask81(unit, 1);
            }
            SyncPairedAbilityState(unit, ability);
        }
        CopyEncodedTextToBuffer(line, text);
        break;
    }
    case UNIT_EVENT_REMOVE_EQUIPMENT: {
        u16 equipped[UNIT_EVENT_EQUIPMENT_COUNT];
        s32 n;
        s32 i;
        u16 picked;

        gUnitEventClearCallbacks[0](equipped, sizeof(equipped));
        for (i = 0, n = 0; i < 5; i++) {
            if (unit->equipment[i] != 0)
                equipped[n++] = unit->equipment[i];
        }
        if (variant_index == 3) {
            n = 1;
            picked = 0;
            text = gUnitEventMessagePointers[736];
        } else if (n == 0) {
            picked = 0;
            text = gUnitEventMessagePointers[737];
        } else {
            picked = equipped[(s16)NextRandom15() % n];
            text = gUnitEventContentNamePointers[GetItemProperty(picked, 0)];
            result = picked | UNIT_EVENT_ITEM_ICON_TAG;
        }
        if (n != 0)
            RemoveEquipmentForUnitEvent(unit, picked);
        CopyEncodedTextToBuffer(line, text);
        break;
    }
    case UNIT_EVENT_RAISE_SAVE_BYTE12: {
        u8 save_value = ReadSaveByte(12);

        if (variant_index == 0) {
            if (save_value <= 1)
                save_value = 1;
        } else if (variant_index == 1) {
            if (save_value <= 2)
                save_value = 2;
        } else {
            save_value = 3;
        }
        if (save_value == 1)
            text = gUnitEventMessagePointers[733];
        else if (save_value == 2)
            text = gUnitEventMessagePointers[734];
        else
            text = gUnitEventMessagePointers[735];
        if (ReadSaveByte(12) < save_value)
            WriteSaveByte(12, save_value);
        CopyEncodedTextToBuffer(line, text);
        break;
    }
    case UNIT_EVENT_REMOVE_GIL: {
        u16 amount = 20000 / gUnitEventReductionDivisors[variant_index];

        if (gUnitEventCurrency.gil <= amount)
            amount = gUnitEventCurrency.gil;
        gUnitEventCurrency.gil -= amount;
        line += WriteUnsignedNumberText(line, amount);
        CopyEncodedTextToBuffer(line, gUnitEventMessagePointers[732]);
        result = UNIT_EVENT_GIL_ICON_TAG;
        break;
    }
    }
    return result;
}
