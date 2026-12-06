#include "items/stat_properties.h"
#include "jobs/shared-unit-model/interfaces/080ca6fc_get_unit_equipped_stat26_exact_types.h"
s32 ReadUnitMagicResistance(UnitStatView *unit, u8 include_equipment) __asm__("GetUnitEquippedStat26");

s32 ReadUnitMagicResistance(UnitStatView *unit, u8 include_equipment)
{
 s16 magic_resistance = unit->base_magic_resistance;
 s32 signed_magic_resistance;
 if (include_equipment != 0) {
  u32 equipment_magic_resistance = 0;
  u16 *equipment = unit->equipment;
  s32 slots_remaining = 4;
  do {
   u32 item_id = *equipment;
   if (item_id != 0)
    equipment_magic_resistance += ItemProperty(item_id, ITEM_STAT_MAGIC_RESISTANCE);
   equipment++;
   slots_remaining--;
  } while (slots_remaining >= 0);
  {
   s32 signed_base_magic_resistance = magic_resistance;
   u32 total_magic_resistance = (u32)signed_base_magic_resistance + equipment_magic_resistance;
   magic_resistance = total_magic_resistance;
  }
 }
 signed_magic_resistance = (s16)magic_resistance;
 if (signed_magic_resistance > 999)
  signed_magic_resistance = 999;
 return signed_magic_resistance;
}
