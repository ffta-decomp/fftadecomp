#ifndef FFTA_ITEM_PROPERTY_ACCESS_H
#define FFTA_ITEM_PROPERTY_ACCESS_H

#include "items/stat_properties.h"

#define ITEM_PROPERTY_NAME_ID 0
#define ITEM_PROPERTY_EQUIPMENT_CATEGORY 3
/* The getter returns the original unsigned byte; AIO edits this field as SByte. */
#define ITEM_PROPERTY_RANGE_BYTE 5
#define ITEM_PROPERTY_ABILITY_SET_ID 18

/* Keep the selected item getter and its save-dependent stat rules. */
#define ReadItemNameId(item) GetItemProperty((item), ITEM_PROPERTY_NAME_ID)
#define ReadItemEquipmentCategory(item) GetItemProperty((item), ITEM_PROPERTY_EQUIPMENT_CATEGORY)
#define ReadItemRangeByte(item) GetItemProperty((item), ITEM_PROPERTY_RANGE_BYTE)
#define ReadItemWeaponAttack(item) GetItemProperty((item), ITEM_STAT_WEAPON_ATTACK)
#define ReadItemMagicPower(item) GetItemProperty((item), ITEM_STAT_MAGIC_POWER)
#define ReadItemAbilitySetId(item) GetItemProperty((item), ITEM_PROPERTY_ABILITY_SET_ID)

#endif
