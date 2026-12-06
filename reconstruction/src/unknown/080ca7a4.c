#include "items/property_access.h"
#include "ffta/unsigned_types.h"
#include "items/stat_properties.h"

struct ItemDefinition {
    u16 name_id;
    u16 unknown_at_02;
    u16 unknown_at_04;
    u16 unknown_at_06;
    u8 properties_at_08[6];
    u16 unknown_at_0e;
    signed char weapon_attack;
    signed char weapon_defense;
    signed char magic_power;
    signed char magic_resistance;
    signed char speed;
    signed char evasion;
    signed char move;
    signed char jump;
    u8 unknown_at_18[5];
    u8 ability_set;
    u8 unknown_at_1e[2];
};

typedef char ItemDefinitionSizeMustBe32[(sizeof(struct ItemDefinition) == 32) ? 1 : -1];

extern const struct ItemDefinition gItems[];
extern u8 ReadSaveByte(u16 index);

/* Selectors name only fields whose role is supported by callers or data use. */
u32 GetItemProperty(u16 item_id, u8 property)
{
    const struct ItemDefinition *item = &gItems[item_id];

    switch (property) {
    case ITEM_PROPERTY_NAME_ID: return item->name_id;
    case 1: return item->unknown_at_02;
    case 2: return item->unknown_at_04;
    case ITEM_PROPERTY_EQUIPMENT_CATEGORY: return item->properties_at_08[0];
    case 4: return item->properties_at_08[1];
    case 5: return item->properties_at_08[2];
    case 6: return item->properties_at_08[3];
    case 7: return item->properties_at_08[4];
    case 8: return item->properties_at_08[5];
    case 9: return item->unknown_at_0e;
    case ITEM_STAT_WEAPON_ATTACK:
        if (ReadSaveByte(13)) return item->weapon_attack;
        else {
            u32 value = item->weapon_attack;
            if (item_id == 51) value += ReadSaveByte(1);
            if (value > 255) value = 255;
            return value;
        }
    case ITEM_STAT_WEAPON_DEFENSE:
        if (ReadSaveByte(13)) return item->weapon_defense;
        else {
            u32 value = item->weapon_defense;
            if (item_id == 302) value += ReadSaveByte(3);
            if (value > 255) value = 255;
            return value;
        }
    case ITEM_STAT_MAGIC_POWER:
        if (ReadSaveByte(13)) return item->magic_power;
        else {
            u32 value = item->magic_power;
            if (item_id == 148) value += ReadSaveByte(2);
            if (value > 255) value = 255;
            return value;
        }
    case ITEM_STAT_MAGIC_RESISTANCE:
        if (ReadSaveByte(13)) return item->magic_resistance;
        else {
            u32 value = item->magic_resistance;
            if (item_id == 286) value += ReadSaveByte(4);
            if (value > 255) value = 255;
            return value;
        }
    case ITEM_STAT_SPEED: return item->speed;
    case ITEM_STAT_EVASION: return item->evasion;
    case ITEM_STAT_MOVE: return item->move;
    case ITEM_STAT_JUMP: return item->jump;
    case ITEM_PROPERTY_ABILITY_SET_ID: return item->ability_set;
    default: return 0;
    }
}

/* Keep the original zero-filled alignment after this independently built span. */
asm(".align 2, 0");
