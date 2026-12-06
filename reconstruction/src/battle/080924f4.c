/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080924F4.c
 * Original SHA-256: d210844f3bad35f513d33ef0645f8c7eef2b4550d0344c52805eadf4fa8a4452
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct Unit080924F4 Unit080924F4;
typedef struct Context080924F4 Context080924F4;
typedef struct {
    Unit080924F4 *unit;
} Entry080924F4;

extern u8 ReadSaveByte(u16 flag) __asm__("func_080C95A8");
extern u8 UnitIsInContextSlots(Context080924F4 *context, Unit080924F4 *unit) __asm__("func_0809A9F0");
extern u8 UnitStateEBHasBit4(Unit080924F4 *unit) __asm__("func_080CDB54");
extern u8 UnitStateEBHasBit5(Unit080924F4 *unit) __asm__("func_080CDB6C");
extern u8 UnitStateE8HasBit7(Unit080924F4 *unit) __asm__("func_080CD944");
extern u8 UnitField27HasBit13(Unit080924F4 *unit) __asm__("func_080C8260");
extern Entry080924F4 *FindLowestEligibleUnitRecord(Context080924F4 *context, Unit080924F4 *unit) __asm__("func_080970E8");
extern u8 UnitField27HasBit15(Unit080924F4 *unit) __asm__("func_080C8240");
extern u8 UnitField27HasBit12(Unit080924F4 *unit) __asm__("func_080C8298");

/* Complete [0x080924F4, 0x080925A2): 174 bytes, 75 instructions. */
u8 UnitMatchesContextStatusRule(Unit080924F4 *unit, Context080924F4 *context) __asm__("func_080924F4");
u8 UnitMatchesContextStatusRule(Unit080924F4 *unit, Context080924F4 *context)
{
    Entry080924F4 *entry;
    u16 flag;

    if ((ReadSaveByte(13) && UnitIsInContextSlots(context, unit)) ||
        UnitStateEBHasBit4(unit) || UnitStateEBHasBit5(unit) ||
        UnitStateE8HasBit7(unit) || UnitField27HasBit13(unit))
        return 1;

    entry = FindLowestEligibleUnitRecord(context, unit);
    if (entry) {
        if (!ReadSaveByte(13))
            return 0;
        if (UnitIsInContextSlots(context, entry->unit))
            return 1;
        return 0;
    }

    if (UnitField27HasBit15(unit) || UnitField27HasBit12(unit))
        flag = 6;
    else
        flag = 5;
    if (!ReadSaveByte(flag))
        return 0;
    return 1;
}
