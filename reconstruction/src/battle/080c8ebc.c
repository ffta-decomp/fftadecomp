/* CollectUnitJobProperty12Values: [0x080C8EBC, 0x080C9076), 442 bytes.
 * Writes a list of bytes for a unit into output and returns how many were
 * written.  A unit for which UnitField27HasBit15 or UnitField27HasBit13 holds, or whose
 * byte 4 is 0x0A, 9 or 0x5E, lists the selector 0x0C value of the record
 * FindJobForAbilityIndex finds for each index below count whose ability_states byte
 * is not zero, skipping zero values and values already listed.  Any other
 * unit lists the selector 0x0C value of record bit - 3 for each bit that
 * GetGameFlag reports set in the range its selector 3 value chooses.
 * The first list starts with 1 when neither UnitField27HasBit13 nor UnitField27HasBit15
 * holds, the second unless UnitJobIdIs24 holds.
 */
#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080C8EBC.c; SHA256 0d8990ef723aef66fa5b5aff26a1c06c9576821ca8d6455eea489d8ae1b49c40; upstream contributors; original notices retained; no additional license grant inferred. */

/* func_080C9F88 stores count from func_080C9ED8, whose largest result is
 * 0x8E; that bounds the index used here.  The next member known from
 * ReadUnitField is at 0xD0, so 0xCE and 0xCF are not accounted for.
 */
typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
    u8 unknown_2A[0x0A];
    u8 ability_state_count;
    u8 unknown_35[0x0B];
    u8 ability_states[0x8E];
} UnitJobPropertyListView;

u8 UnitField27HasBit15(void *data) __asm__("func_080C8240");
u8 UnitField27HasBit13(const UnitJobPropertyListView *object) __asm__("func_080C8260");
u8 UnitByte04Equals(const void *object, u8 category) __asm__("func_080C8194");
s32 ReadUnitField(const void *object, u32 selector) __asm__("func_080C7EA4");
u8 FindJobForAbilityIndex(u8 category, u16 value) __asm__("func_080C94D0");
u32 GetJobProperty(u8 first, u8 second, u8 selector) __asm__("func_080C8570");
u8 UnitJobIdIs24(const void *object) __asm__("func_080C8228");
u8 GetGameFlag(u16 bitIndex) __asm__("func_080C9540");

u8 CollectUnitJobProperty12Values(UnitJobPropertyListView *unit, u8 *output) __asm__("func_080C8EBC");
u8 CollectUnitJobProperty12Values(UnitJobPropertyListView *unit, u8 *output)
{
    u8 *cursor = output;
    s32 index;

    if (UnitField27HasBit15(unit) || UnitField27HasBit13(unit) ||
        UnitByte04Equals(unit, 0x0A) || UnitByte04Equals(unit, 9) ||
        UnitByte04Equals(unit, 0x5E)) {
        u8 category = ReadUnitField(unit, 3);

        if (!UnitField27HasBit13(unit) && !UnitField27HasBit15(unit) &&
            (UnitByte04Equals(unit, 0x0A) || UnitByte04Equals(unit, 9) ||
             UnitByte04Equals(unit, 0x5E)))
            *cursor++ = 1;
        for (index = 1; index < unit->ability_state_count; index++) {
            if (unit->ability_states[index] != 0) {
                u8 entry = FindJobForAbilityIndex(category, index);
                u8 value = GetJobProperty(entry, entry, 0x0C);

                if (value != 0) {
                    u32 scan;
                    s32 unique = 1;

                    for (scan = 0; scan < cursor - output; scan++) {
                        if (output[scan] == value) {
                            unique = 0;
                            break;
                        }
                    }
                    if (unique == 1) {
                        *cursor++ = value;
                    }
                }
            }
        }
    } else {
        s32 first = 5;
        s32 last = 15;
        s32 entry;

        switch ((u32)ReadUnitField(unit, 3)) {
        case 2:
            first = 16;
            last = 22;
            break;
        case 3:
            first = 23;
            last = 30;
            break;
        case 4:
            first = 31;
            last = 38;
            break;
        case 5:
            first = 39;
            last = 46;
            break;
        }
        if (!UnitJobIdIs24(unit))
            *cursor++ = 1;
        entry = first - 3;
        for (index = first; index <= last; index++, entry++) {
            if (GetGameFlag(index))
                *cursor++ = GetJobProperty(entry, entry, 0x0C);
        }
    }
    return cursor - output;
}
