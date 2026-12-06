#ifndef FFTA_UNIT_PROPERTY_ACCESS_H
#define FFTA_UNIT_PROPERTY_ACCESS_H

#include "jobs/growth_properties.h"

/* Job selectors passed through GetUnitProperty, which applies the unit
 * override and job fallback rules. */
#define JOB_PROPERTY_BASE_HP 23
#define JOB_PROPERTY_BASE_MP 24
#define JOB_PROPERTY_BASE_WEAPON_ATTACK 26
#define JOB_PROPERTY_BASE_WEAPON_DEFENSE 27
#define JOB_PROPERTY_BASE_MAGIC_POWER 28
#define JOB_PROPERTY_BASE_MAGIC_RESISTANCE 29
#define JOB_PROPERTY_BASE_MOVE 30
#define JOB_PROPERTY_BASE_JUMP 31
#define JOB_PROPERTY_BASE_EVASION 32

#define ReadUnitJobBaseHp(unit) GetUnitProperty((unit), JOB_PROPERTY_BASE_HP)
#define ReadUnitJobBaseMp(unit) GetUnitProperty((unit), JOB_PROPERTY_BASE_MP)
#define ReadUnitJobBaseWeaponAttack(unit) GetUnitProperty((unit), JOB_PROPERTY_BASE_WEAPON_ATTACK)
#define ReadUnitJobBaseWeaponDefense(unit) GetUnitProperty((unit), JOB_PROPERTY_BASE_WEAPON_DEFENSE)
#define ReadUnitJobBaseMagicPower(unit) GetUnitProperty((unit), JOB_PROPERTY_BASE_MAGIC_POWER)
#define ReadUnitJobBaseMagicResistance(unit) GetUnitProperty((unit), JOB_PROPERTY_BASE_MAGIC_RESISTANCE)
#define ReadUnitJobBaseEvasion(unit) GetUnitProperty((unit), JOB_PROPERTY_BASE_EVASION)

#define ReadUnitJobHpGrowthTenths(unit) GetUnitProperty((unit), JOB_PROPERTY_HP_GROWTH_TENTHS)
#define ReadUnitJobMpGrowthTenths(unit) GetUnitProperty((unit), JOB_PROPERTY_MP_GROWTH_TENTHS)
#define ReadUnitJobSpeedGrowthTenths(unit) GetUnitProperty((unit), JOB_PROPERTY_SPEED_GROWTH_TENTHS)
#define ReadUnitJobWeaponAttackGrowthTenths(unit) GetUnitProperty((unit), JOB_PROPERTY_WEAPON_ATTACK_GROWTH_TENTHS)
#define ReadUnitJobWeaponDefenseGrowthTenths(unit) GetUnitProperty((unit), JOB_PROPERTY_WEAPON_DEFENSE_GROWTH_TENTHS)
#define ReadUnitJobMagicPowerGrowthTenths(unit) GetUnitProperty((unit), JOB_PROPERTY_MAGIC_POWER_GROWTH_TENTHS)
#define ReadUnitJobMagicResistanceGrowthTenths(unit) GetUnitProperty((unit), JOB_PROPERTY_MAGIC_RESISTANCE_GROWTH_TENTHS)

#endif
