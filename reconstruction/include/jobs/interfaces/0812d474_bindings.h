#include "ffta/types.h"
struct RosterRuleState { u8 unknown_0000[0x1f64]; u32 value; };
typedef char RuleOffsetCheck[(unsigned)&((struct RosterRuleState *)0)->value == 0x1f64 ? 1 : -1];
extern struct RosterRuleState gRosterRuleState;
extern u32 ReadUnitField(const u8 *unit, u8 selector);
extern u8 IsPrimaryRosterUnit(const u8 *unit);
extern u8 HasCompatibleActorTargetChoice(const u8 *actor, const u8 *target);
extern u8 HasEquippedItemCategory(const u8 *unit, const u16 *categories, s32 count);






/* Existing exact data views: src/battle/action-calculation/0812da0c.c:6-7. */
extern const u8 gActionList49[];
extern const u8 gActionList65[];
