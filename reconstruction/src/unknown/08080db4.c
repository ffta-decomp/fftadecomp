#define ADDRESS_03002818 0x03002818U

#include "ffta/unsigned_types.h"



extern void JobChangeUpdateDerivedBytes(u8 *unit);
extern u32 JobChangeReadEquipmentValue16(const u8 *unit);
extern u32 JobChangeRefreshDerivedByte(u8 *unit);
extern u32 JobChangeReadCombinedEquipmentValue(const u8 *unit);

void CoreScene34_00080DB4(u8 *unit)
{
    JobChangeUpdateDerivedBytes(unit);

    *(volatile u16 *)(*(u8 * volatile *)ADDRESS_03002818 + 0x1CF2) =
        (u16)JobChangeReadEquipmentValue16(unit);

    *(volatile u16 *)(*(u8 * volatile *)ADDRESS_03002818 + 0x1CF4) =
        (u16)JobChangeRefreshDerivedByte(unit);

    *(volatile u16 *)(*(u8 * volatile *)ADDRESS_03002818 + 0x1CF6) =
        (u16)JobChangeReadCombinedEquipmentValue(unit);
}
