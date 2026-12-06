#ifndef FFTA_ITEM_STAT_PROPERTIES_H
#define FFTA_ITEM_STAT_PROPERTIES_H

/* GetItemProperty selector IDs for the item record's stat bytes at 0x10–0x17. */
enum ItemStatProperty {
    ITEM_STAT_WEAPON_ATTACK = 10,
    ITEM_STAT_WEAPON_DEFENSE = 11,
    ITEM_STAT_MAGIC_POWER = 12,
    ITEM_STAT_MAGIC_RESISTANCE = 13,
    ITEM_STAT_SPEED = 14,
    ITEM_STAT_EVASION = 15,
    ITEM_STAT_MOVE = 16,
    ITEM_STAT_JUMP = 17
};

#endif
