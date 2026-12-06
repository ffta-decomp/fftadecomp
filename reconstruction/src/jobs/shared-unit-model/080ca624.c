#include "items/stat_properties.h"
#include "jobs/shared-unit-model/interfaces/080ca624_get_unit_equipped_stat20_exact_types.h"
s32 ReadUnitWeaponAttack(UnitStatView *unit, u8 include_equipment) __asm__("GetUnitEquippedStat20");

s32 ReadUnitWeaponAttack(UnitStatView *unit, u8 include_equipment)
{
 s16 weapon_attack = unit->base_weapon_attack;
 s32 signed_weapon_attack;
 if (include_equipment != 0) {
  u32 equipment_weapon_attack = 0;
  u16 *equipment = unit->equipment;
  s32 slots_remaining = 4;
  do {
   u32 item_id = *equipment;
   if (item_id != 0)
    equipment_weapon_attack += ItemProperty(item_id, ITEM_STAT_WEAPON_ATTACK);
   equipment++;
   slots_remaining--;
  } while (slots_remaining >= 0);
  {
   s32 signed_base_weapon_attack = weapon_attack;
   u32 total_weapon_attack = (u32)signed_base_weapon_attack + equipment_weapon_attack;
   weapon_attack = total_weapon_attack;
  }
 }
 signed_weapon_attack = (s16)weapon_attack;
 if (signed_weapon_attack > 999)
  signed_weapon_attack = 999;
 return signed_weapon_attack;
}
