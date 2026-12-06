#include "items/stat_properties.h"
#include "jobs/shared-unit-model/interfaces/080ca6b4_get_unit_equipped_stat22_exact_types.h"
s32 ReadUnitWeaponDefense(UnitStatView *unit, u8 include_equipment) __asm__("GetUnitEquippedStat22");

s32 ReadUnitWeaponDefense(UnitStatView *unit, u8 include_equipment)
{
 s16 weapon_defense = unit->base_weapon_defense;
 s32 signed_weapon_defense;
 if (include_equipment != 0) {
  u32 equipment_weapon_defense = 0;
  u16 *equipment = unit->equipment;
  s32 slots_remaining = 4;
  do {
   u32 item_id = *equipment;
   if (item_id != 0)
    equipment_weapon_defense += ItemProperty(item_id, ITEM_STAT_WEAPON_DEFENSE);
   equipment++;
   slots_remaining--;
  } while (slots_remaining >= 0);
  {
   s32 signed_base_weapon_defense = weapon_defense;
   u32 total_weapon_defense = (u32)signed_base_weapon_defense + equipment_weapon_defense;
   weapon_defense = total_weapon_defense;
  }
 }
 signed_weapon_defense = (s16)weapon_defense;
 if (signed_weapon_defense > 999)
  signed_weapon_defense = 999;
 return signed_weapon_defense;
}
