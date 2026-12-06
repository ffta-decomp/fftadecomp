/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CA580.c
 * Original SHA-256: d1f7498183b08469937c771c830a6057a9c4c2a0e2afec40b175127754206683
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"
#include "items/stat_properties.h"

typedef struct {
    u8 unknown_00[0x2A];
    u16 equipment[5];
    u8 unknown_34[0x9E];
    s16 base_speed;
} UnitSpeedView;

s32 func_080CA7A4(u16 entry, u8 selector);

s32 ReadUnitSpeedWithEquipment(const void *object) __asm__("func_080CA580");

s32 ReadUnitSpeedWithEquipment(const void *object)
{
    const UnitSpeedView *unit = object;
    s16 speed = unit->base_speed;
    s32 equipment_speed_bonus = 0;
    s32 equipment_slot;

    for (equipment_slot = 0; equipment_slot < 5; equipment_slot++) {
        if (unit->equipment[equipment_slot] != 0)
            equipment_speed_bonus += func_080CA7A4(unit->equipment[equipment_slot], ITEM_STAT_SPEED);
    }
    speed += equipment_speed_bonus;
    if (speed < 0)
        speed = 0;
    return speed;
}
