/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
#include "jobs/unit_property_access.h"
typedef signed short s16;
typedef signed int s32;
typedef struct UnitGrowthValues {
    u8 prefix[9];
    u8 level;
    u8 experience;
    u8 unknown_11[15];
    u16 max_hp;
    u16 unknown_28;
    u16 max_mp;
    u16 base_weapon_attack;
    u16 base_weapon_defense;
    u16 base_magic_power;
    u16 base_magic_resistance;
    u8 unknown_40[170];
    s16 base_speed;
} UnitGrowthValues;
#define OFFSET(T,M) ((u32)&(((T*)0)->M))
typedef char LevelOffset[OFFSET(UnitGrowthValues, level)==9?1:-1];
typedef char MaxHpOffset[OFFSET(UnitGrowthValues, max_hp)==26?1:-1];
typedef char MaxMpOffset[OFFSET(UnitGrowthValues, max_mp)==30?1:-1];
typedef char MagicResistanceOffset[OFFSET(UnitGrowthValues, base_magic_resistance)==38?1:-1];
typedef char SpeedOffset[OFFSET(UnitGrowthValues, base_speed)==210?1:-1];
extern u32 UnitGrowthBypass(const UnitGrowthValues *);
extern u32 GetUnitProperty(const void *,u8);
extern s32 DivideSigned(s32,s32);
extern s32 ModuloSigned(s32,s32);
extern u32 NextRandom(void);


/* Expand the original if block directly. Each field keeps its own type,
 * zero skip, conditional random draw, reloads and cap; no wrapper loop. */
#define ADVANCE_STAT_GROWTH(field, read_growth) \
    if (unit->field != 0) { \
        growth = read_growth(unit); \
        unit->field += DivideSigned(growth, 10); \
        growth = ModuloSigned(growth, 10); \
        if (growth != 0) { \
            if ((s16)ModuloSigned((s16)NextRandom(), 10) < growth) \
                unit->field++; \
        } \
        if (unit->field > 999) \
            unit->field = 999; \
    }

/* The level advances before the bypass query. Growth fields retain
 * their original widths and are reloaded after every opaque arithmetic/RNG call. */
u32 AdvanceUnitLevelAndGrowth(UnitGrowthValues *unit) __asm__("AdvanceUnitProgressionAndGrowth");

u32 AdvanceUnitLevelAndGrowth(UnitGrowthValues *unit)
{
    s32 growth;
    unit->level++;
    unit->experience = 0;
    if ((u8)UnitGrowthBypass(unit))
        return 1;
    if (unit->level > 50) {
        unit->level = 50;
        unit->experience = 99;
        return 0;
    }
    ADVANCE_STAT_GROWTH(max_hp, ReadUnitJobHpGrowthTenths)
    ADVANCE_STAT_GROWTH(max_mp, ReadUnitJobMpGrowthTenths)
    ADVANCE_STAT_GROWTH(base_speed, ReadUnitJobSpeedGrowthTenths)
    ADVANCE_STAT_GROWTH(base_weapon_attack, ReadUnitJobWeaponAttackGrowthTenths)
    ADVANCE_STAT_GROWTH(base_weapon_defense, ReadUnitJobWeaponDefenseGrowthTenths)
    ADVANCE_STAT_GROWTH(base_magic_power, ReadUnitJobMagicPowerGrowthTenths)
    ADVANCE_STAT_GROWTH(base_magic_resistance, ReadUnitJobMagicResistanceGrowthTenths)
    return 1;
}

#undef ADVANCE_STAT_GROWTH
