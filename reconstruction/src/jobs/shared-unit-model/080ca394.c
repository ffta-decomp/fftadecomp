/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CA394.c
 * Original SHA-256: 1cd7edb42fb2673dbbbba8e9c27b8bf9b3ed7856d4906b693ff3e0d6c4bdd50c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "jobs/unit_property_access.h"
#include "abi/upstream/shubshub/ffta.h"

/* 0x080CA394..0x080CA3EC: 88 bytes. */
typedef struct {
    u8 unknown_00[0x2A];
    u16 equipment[5];
    u8 unknown_34[9];
    u8 status;
} Unit;

extern s8 func_080C92F0(Unit *unit, u32 field);
extern s32 func_080CA7A4(u16 id, u32 field);

s8 func_080CA394(Unit *unit)
{
    s8 effective_move = func_080C92F0(unit, JOB_PROPERTY_BASE_MOVE);
    s32 equipment_modifier;
    s32 slot_index;

    if (unit->status == 1)
        effective_move++;
    equipment_modifier = 0;
    for (slot_index = 0; slot_index < 5; slot_index++) {
        if (unit->equipment[slot_index] != 0)
            equipment_modifier += func_080CA7A4(unit->equipment[slot_index], 16);
    }
    effective_move += equipment_modifier;
    if (effective_move < 0)
        effective_move = 0;
    return effective_move;
}
