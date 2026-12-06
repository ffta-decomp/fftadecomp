/* Imported/adapted from shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c; Parked/08132CB8/08132CB8.c; original SHA256 41c94a50445eddb905ae5403b45ce951ff8344fa19b5449c849e694781ff1b1e. Upstream contributors; original notices retained; no additional license grant inferred. */
#include "ffta/types.h"
#include "items/property_access.h"

// 0x08132CB8..0x08132D84: 204 bytes.
typedef struct {
    u8 unknown_00[8];
    void *unit;
    u8 unknown_0C[0x0C];
    u16 selected_entry;
} PickState;

extern s32 ReadUnitField(void *unit, u8 field);
extern s32 GetItemProperty(u16 entry, u8 selector);
extern s16 NextRandom15(void);
extern void ReplaceEquipmentSlotForScan(void *unit, int, u8);
extern void ScanEquipmentMask81(void *unit, int);
extern u8 EffectDirect_00131BB8(void *unit);
extern void RemoveInventoryItem(u16, int);
extern void AddInventoryItem(u16, int);
extern void UpdateUnitDerivedBytes(void *unit);

int EffectDirect_00132CB8(PickState *state, u16 equipment_category)
{
    u8 found[8];
    int count = 0;
    int i;
    s32 pick;
    u16 entry;

    for (i = 0; i < 5; i++) {
        pick = ReadUnitField(state->unit, 0x1D + i);
        if (pick && ReadItemEquipmentCategory(pick) == equipment_category)
            found[count++] = i;
    }
    if (count == 0)
        return 0;
    pick = found[NextRandom15() % count];
    entry = ReadUnitField(state->unit, 0x1D + pick);
    state->selected_entry = entry;
    ReplaceEquipmentSlotForScan(state->unit, 0, pick);
    ScanEquipmentMask81(state->unit, 1);
    if (EffectDirect_00131BB8(state->unit))
        RemoveInventoryItem(entry, 1);
    if (EffectDirect_00131BB8(*(void **)state))
        AddInventoryItem(entry, 1);
    UpdateUnitDerivedBytes(state->unit);
    return 1;
}
