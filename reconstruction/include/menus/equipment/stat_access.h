#ifndef FFTA_EQUIPMENT_STAT_ACCESS_H
#define FFTA_EQUIPMENT_STAT_ACCESS_H

/* Source aliases for equipment displays. Each translation unit retains its
 * own declarations for the original calling convention. */
#define ReadDisplayedMove func_080CA394
#define ReadDisplayedJump func_080CA610
#define ReadDisplayedEvasion func_080CA5C4
#define ReadDisplayedWeaponAttack func_080CA520
#define ReadDisplayedWeaponDefense func_080CA550
#define ReadDisplayedMagicPower func_080CA538
#define ReadDisplayedMagicResistance func_080CA568
#define ReadDisplayedSpeed func_080CA580
#define RefreshEquipmentMovementCache func_080CA2E8

#endif
