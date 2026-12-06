#include "abi/interfaces/080ca150_unit_model_c01.h"

u32 ReadUnitMagicResistanceCapped(const u8 *unit) __asm__("GetUnitStat26Capped");

u32 ReadUnitMagicResistanceCapped(const u8 *unit)
{
    s32 result = (s32)UnitModelCall_CA6FC(unit, 1);
    return (u32)(result > 999 ? 999 : result);
}
