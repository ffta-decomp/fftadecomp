/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0812E3B0.c
 * Original SHA-256: f9971d2904f4c2eb162f510684a10da310a3f4b2ff95364d26ec18308a4770d0
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[6];
    u8 ability_list;
    u8 unknown_07[0x35];
    u8 slot_c_index;
} UnitAbilitySlotCView;

typedef struct {
    u8 unknown_00[4];
    u16 table_index;
} AbilityListRangeIndexView;

typedef struct {
    u8 unknown_00;
    u8 low;
    u8 high;
    u8 unknown_03;
} RangeEncodingRecord;

extern const u8 *GetAbilityListEntry(u8 ability_list, u8 slot_c_index) __asm__("func_080CD480");
extern const RangeEncodingRecord gAbilityRangeRecords[] __asm__("data_0852736C");

/* Target: [0x0812E3B0, 0x0812E3E8), 56 bytes. */
u8 ReadAbilitySlotCRangeLimit(const UnitAbilitySlotCView *selection) __asm__("func_0812E3B0");
u8 ReadAbilitySlotCRangeLimit(const UnitAbilitySlotCView *selection)
{
    const AbilityListRangeIndexView *info = (const AbilityListRangeIndexView *)GetAbilityListEntry(selection->ability_list, selection->slot_c_index);

    if (info->table_index != 0) {
        const RangeEncodingRecord *record = &gAbilityRangeRecords[info->table_index];
        u32 low = record->low >> 5;
        u32 high = record->high;

        return ((high & 3) << 3) | low;
    }
    return 0;
}
