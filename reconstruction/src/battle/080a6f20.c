/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080A6F20.c
 * Original SHA-256: f9f5a0da085cd4c480a02e1559b50413aa9b4e6789ba10a328cab51ba7591a8b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x080A6F20: 286 bytes. */
typedef struct {
    void *data;
} Object;

typedef struct {
    Object *object;
    u8 unknown_04[5];
    u8 status;
    u16 unknown_0a;
    u16 flags;
    u16 unknown_0e;
    union {
        u32 conditions;
        struct {
            u16 type;
            u16 unknown_12;
        } fields;
    } value;
    u8 unknown_14[0x0c];
} SelectionInfo;

typedef struct {
    SelectionInfo info;
    u8 unknown_20[0x0c];
} SelectionEntry;

typedef struct {
    Object *object;
    u8 unknown_04[0x1c];
    SelectionEntry entries[15];
    u8 unknown_2b4[0x0c];
    u8 count;
} SelectionState;

typedef struct {
    SelectionState states[14];
    u8 unknown_26b8[5];
    u8 count;
} SelectionCollection;

u8 ReadSaveByte(u32 id) __asm__("func_080C95A8");
u8 GetGameFlag(u32 id) __asm__("func_080C9540");
u8 UnitField27HasBit15(const void *object) __asm__("func_080C8240");
u8 IsReservedBattleUnitRecord(const Object *object) __asm__("func_0809AA10");
u8 UnitField19IsZero(const void *object) __asm__("func_080C8280");
u8 UnitPassesSaveGatedStatusPair(const void *object) __asm__("func_08130834");

u8 CollectionHasSaveGatedStatusPairTarget(SelectionCollection *collection) __asm__("func_080A6F20");
u8 CollectionHasSaveGatedStatusPairTarget(SelectionCollection *collection)
{
    s32 i, j;
    s32 state_count, entry_count;
    SelectionState *state;
    SelectionInfo *info;
    SelectionInfo *entry;

    if (!ReadSaveByte(13) || !GetGameFlag(65))
        return 0;

    state_count = collection->count;
    for (i = 0; i < state_count; i++) {
        state = &collection->states[i];
        info = (SelectionInfo *)state;
        if (state->object == 0 || UnitField27HasBit15(state->object->data))
            continue;
        if (IsReservedBattleUnitRecord(state->object)) {
            if (GetGameFlag(66) == 1)
                continue;
        } else {
            if (GetGameFlag(66) == 0)
                continue;
        }
        if (info->status == 11)
            continue;
        if (info->status == 12)
            continue;
        if (info->value.fields.type == 0x109)
            continue;

        entry_count = state->count;
        for (j = 0; j < entry_count; j++) {
            if (state->count < j)
                entry = 0;
            else
                entry = &state->entries[j].info;
            if ((entry->flags & 0x80) &&
                !UnitField19IsZero(entry->object->data) &&
                !(entry->flags & 0x40) && !(entry->value.conditions & 0x800) &&
                UnitPassesSaveGatedStatusPair(entry->object->data))
                return 1;
        }
    }
    return 0;
}
