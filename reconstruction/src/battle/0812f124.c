/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812F124.c
 * Original SHA-256: 6c388cb3dee57551bfa8d9dfa9fb64c56bc14c27b1bb803a34516449ef746428
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u32 value;
    u8 unknown_04[0x0C];
} UnitTemplateSlotView;

enum { UNIT_TEMPLATE_SLOT_OFFSET = 0x2E78 };

typedef struct {
    u8 unknown_0000[UNIT_TEMPLATE_SLOT_OFFSET];
    UnitTemplateSlotView slots[20];
} UnitTemplateSlotState;

extern UnitTemplateSlotState gUnitTemplateSlotState __asm__("g_state_02000000");
extern s32 GetUnitTemplateSlotIndex(const void *object) __asm__("func_080C9428");

UnitTemplateSlotView *FindEmptyUnitTemplateSlot(const void *object) __asm__("func_0812F124");
UnitTemplateSlotView *FindEmptyUnitTemplateSlot(const void *object)
{
    s32 index = GetUnitTemplateSlotIndex(object);

    if (index >= 0) {
        u32 base = (u32)&gUnitTemplateSlotState;
        u32 displacement = index * sizeof(UnitTemplateSlotView);
        const UnitTemplateSlotView *slot = (const UnitTemplateSlotView *)(
            base + displacement + UNIT_TEMPLATE_SLOT_OFFSET);

        if (slot->value == 0) {
            u32 table = base + UNIT_TEMPLATE_SLOT_OFFSET;
            return (UnitTemplateSlotView *)(displacement + table);
        }
    }
    return 0;
}
