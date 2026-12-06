/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08131FD4.c
 * Original SHA-256: 293ea401ccbf353bf60b5568013d746d791f4d2e9a1d497d998a07276b1f6861
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0x105];
    u8 value_105;
    u8 unknown_106;
    u8 value_107;
} UnitEquipmentTailView;

typedef struct {
    u8 unknown_00[8];
    UnitEquipmentTailView *unit;
    u8 unknown_0C[2];
    u16 item_id;
    u8 unknown_10[0x16];
    u16 flags;
} EquipmentActionRecord;

s32 ReadUnitField(const void *object, u32 selector) __asm__("func_080C7EA4");
void SetUnitEquipmentSlot(void *object, u16 value, u8 slot) __asm__("func_080CAF78");
u8 ScanEquipmentMask81(void *object, u8 enabled) __asm__("func_080CB54C");
void UpdateUnitDerivedBytes(void *object) __asm__("func_080CA2E8");

void EquipRecordItemInFirstEmptySlot(EquipmentActionRecord *object) __asm__("func_08131FD4");
void EquipRecordItemInFirstEmptySlot(EquipmentActionRecord *object)
{
    s32 slot;

    if ((object->flags & 0x10) == 0) {
        for (slot = 0; slot < 5; slot++) {
            u16 value = ReadUnitField(object->unit, (u8)(slot + 0x1D));

            if (value == 0) {
                UnitEquipmentTailView *unit;

                SetUnitEquipmentSlot(object->unit, object->item_id, slot);
                ScanEquipmentMask81(object->unit, 1);
                unit = object->unit;
                if (object->item_id == unit->value_105)
                    unit->value_105 = unit->value_107;
                break;
            }
        }
        UpdateUnitDerivedBytes(object->unit);
    }
}
