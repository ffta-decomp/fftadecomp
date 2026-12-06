#include "ffta/unsigned_types.h"

/* These names identify proven retail entry addresses, not inferred effects. */
extern u8 StateRule01(const u8 *unit);
extern u8 StateRule02(const u8 *unit);
extern u8 StateRule03(const u8 *unit);
extern u8 StateRule04(const u8 *unit);
extern u8 StateRule05(const u8 *unit);
extern u8 StateRule06(const u8 *unit);
extern u8 StateRule07(const u8 *unit);
extern u8 StateRule08(const u8 *unit);
extern u8 StateRule09(const u8 *unit);
extern u8 StateRule10(const u8 *unit);
extern u8 StateRule11(const u8 *unit);
extern u8 StateRule12(const u8 *unit);
extern u8 StateRule13(const u8 *unit);
extern u8 StateRuleShared(const u8 *unit);
extern u8 ReadCounterD9(const u8 *unit);
extern u8 FallbackRule(const u8 *unit);
extern u8 ReadCounterD8(const u8 *unit);
extern u8 StateRule17(const u8 *unit);
extern u8 StateRule18(const u8 *unit);
extern u8 StateRule19(const u8 *unit);
extern u8 StateRule20(const u8 *unit);
extern u8 StateRule21(const u8 *unit);
extern u8 StateRule22(const u8 *unit);
extern u8 StateRule23(const u8 *unit);
extern u8 StateRule24(const u8 *unit);

/* A 1..24 predicate selector. The caller stores the returned low byte. */
u32 IsolatedCore57_0009DA0C(const u8 *unit, u32 requested_rule)
{
    u32 rule = (u16)requested_rule;

    if (rule == 0)
        rule = 1;
    if (rule > 24)
        rule = 1;

    switch (rule) {
    case 1: if (StateRule01(unit)) return 1; break;
    case 2: if (StateRule02(unit)) return 2; break;
    case 3: if (StateRule03(unit)) return 3; break;
    case 4: if (StateRule04(unit)) return 4; break;
    case 5: if (StateRule05(unit)) return 5; break;
    case 6: if (StateRule06(unit)) return 6; break;
    case 7: if (StateRule07(unit)) return 7; break;
    case 8: if (StateRule08(unit)) return 8; break;
    case 9: if (StateRule09(unit)) return 9; break;
    case 10: if (StateRule10(unit)) return 10; break;
    case 11: if (StateRule11(unit)) return 11; break;
    case 12: if (StateRule12(unit)) return 12; break;
    case 13: if (StateRule13(unit)) return 13; break;
    case 16:
        if (StateRuleShared(unit) && ReadCounterD9(unit) == 1)
            return 16;
        if (FallbackRule(unit) && ReadCounterD8(unit) == 1)
            return 16;
        break;
    case 15:
        if (StateRuleShared(unit) && ReadCounterD9(unit) == 2)
            return 15;
        if (FallbackRule(unit) && ReadCounterD8(unit) == 2)
            return 15;
        break;
    case 14:
        if (StateRuleShared(unit) && ReadCounterD9(unit) == 3)
            return 14;
        if (FallbackRule(unit) && ReadCounterD8(unit) == 3)
            return 14;
        break;
    case 17: if (StateRule17(unit)) return 17; break;
    case 18: if (StateRule18(unit)) return 18; break;
    case 19: if (StateRule19(unit)) return 19; break;
    case 20: if (StateRule20(unit)) return 20; break;
    case 21: if (StateRule21(unit)) return 21; break;
    case 22: if (StateRule22(unit)) return 22; break;
    case 23:
        if (StateRule23(unit) && !FallbackRule(unit))
            return 23;
        break;
    case 24: if (StateRule24(unit)) return 24; break;
    }
    return 0;
}
