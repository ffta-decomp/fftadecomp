/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0812E6A4.c
 * Original SHA-256: 727cd5ad8ef73bd266c59c5898b019f7514f558c98a4d7de751100db6180de76
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0xE8];
    u8 state_bytes[6];
} Unit;

extern u8 ReadUnit3AIndexedRuleId(const void *unit) __asm__("func_080CD4D4");
extern u8 UnitField19IsZero(const void *unit) __asm__("func_080C8280");
extern u8 RequiredStatesAllowedByRule(const u8 *bits, u32 rule_index) __asm__("func_08133ADC");

/* 0812E6A4..0812E6DE: 58 bytes, 26 instructions. */
u8 GetEligibleUnitReactionRule(const Unit *unit) __asm__("func_0812E6A4");
u8 GetEligibleUnitReactionRule(const Unit *unit)
{
    u8 rule_index = ReadUnit3AIndexedRuleId(unit);

    if (rule_index == 0)
        return 0;
    if (UnitField19IsZero(unit))
        return 0;
    if (!RequiredStatesAllowedByRule(unit->state_bytes, rule_index))
        return 0;
    return rule_index;
}
