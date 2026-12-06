/* Method-local interface declarations from the frozen build. */
#include "items/stat_properties.h"
typedef unsigned char u8;
extern u8 UnitStateE9HasBit0(void *unit);
extern int SumEquipmentProperty(void *unit, unsigned property) __asm__("CoreConsumer_000CA4F0");


/* A unit status bit suppresses either property 11 or property 13 adjustment. */
int AddEquippedItemDefenseAdjustment(void *unit, int value, u8 alternate) __asm__("AddUnitPropertyAdjustment");
int AddEquippedItemDefenseAdjustment(void *unit, int value, u8 alternate)
{
    if (!UnitStateE9HasBit0(unit)) {
        value += !alternate ? SumEquipmentProperty(unit, ITEM_STAT_WEAPON_DEFENSE) : SumEquipmentProperty(unit, ITEM_STAT_MAGIC_RESISTANCE);
    }
    return value;
}
