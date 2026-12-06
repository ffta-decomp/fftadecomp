#include "ffta/unsigned_types.h"
struct NestedUnitBranchContext {
    u8 unknown_prefix[2];
    u16 script_pc;
    const u8 *script;
};
struct NestedUnitBranchCommand {
    u8 opcode;
    u8 unit_selector;
    u8 skip_low;
    u8 skip_high;
};
typedef char NestedBranchPcOffset[((u32)&((struct NestedUnitBranchContext *)0)->script_pc == 2) ? 1 : -1];
typedef char NestedBranchScriptOffset[((u32)&((struct NestedUnitBranchContext *)0)->script == 4) ? 1 : -1];
typedef char NestedUnitBranchCommandSize[(sizeof(struct NestedUnitBranchCommand) == 4) ? 1 : -1];
extern u8 *ResolveScriptUnit(u8 selector);
extern int UnitField27HasBit5(const void *unit);
extern int UnitField27HasBit8(const void *unit);
extern int UnitField27HasBit15(const void *unit);
extern int UnitField27HasBit14(const void *unit);
extern int UnitField19IsZero(const void *unit);
extern u8 UnitStateE8HasBit6(const void *unit);
extern u8 UnitStateE9HasBit0(const void *unit);
extern u8 UnitStateE9HasBit3(const void *unit);
extern u8 UnitStateE9HasBit4(const void *unit);
