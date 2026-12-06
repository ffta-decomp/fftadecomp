#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit 21c4f4d08051b4f0a352454948e62c68384409fa; src/080C32C0.c; SHA256 f4e0d50d1cd5afefc3882591f6860268e0de9b53d6192a15b9886c8b2259d4a2; original notices retained. */

/* Complete target [0x080C32C0, 0x080C47A8): 5352 bytes, 2050 instructions,
 * two jump tables (0x080C347C, 8 entries; 0x080C3624, 92 entries) and the
 * literal words 0x00000109, 0x0855187C, 0x000001F3, 0x000002BB, 0x0836D4BC,
 * 0xFFF30000, 0x02000000 and 0x00003C33.
 *
 * Decides whether an AI unit should use ACTION on TARGET: a run of early
 * refusals, a chance adjusted by the target's state, then one test per
 * effect of the action.  The unit is copied whole (0x108 bytes, as in
 * src/080C69C8.c) to try a status effect on the copy. */

typedef struct {
    u8 unknown_00[0x1C];
    u16 unknown_1C;
    u8 unknown_1E[0xD0 - 0x1E];
    s16 unknown_D0;
    u8 unknown_D2[0xE8 - 0xD2];
    u32 status[2];
    u8 unknown_F0[0xF6 - 0xF0];
    u8 x;
    u8 y;
    u8 unknown_F8[0x108 - 0xF8];
} Unit;

/* 20 bytes: the caller, func_080C045C, indexes these with a stride of 20. */
typedef struct {
    u16 id;
    u16 unknown_02;
    u16 effects[3];
    u16 effect_count;
    s16 power;
    s16 unknown_0E;
    s8 chance;
    u8 flags;
    u8 unknown_12[2];
} AiAction;

typedef struct {
    u8 unknown_00[0x19];
    u8 unknown_19;
    u8 unknown_1A[2];
} AbilityRecord;

typedef struct {
    u8 unknown_0000[0x3C33];
    u8 unknown_3C33;
} GlobalState;

typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern const AbilityRecord data_0855187C[];
extern GlobalState g_state_02000000;
extern BufferCopier const data_0836D4BC[];

extern u32 func_08002804(void);
extern void *func_08022840(u32 size);
extern void func_08022854(void *object);
extern u16 func_080C13C8(Unit *unit);
/* u8 selector, where src/080C7EA4.c takes u32: case 49 keeps 0x1D + slot in
 * the top byte and shifts it down for each call (0x080C40EE-0x080C40F2).
 * Retyping the definition changes it (7 bytes). */
extern s32 func_080C7EA4(const void *object, u8 selector);
extern u8 func_080C8240(void *data);
extern u8 func_080C8260(const void *object);
extern u8 func_080C832C(const void *object);
extern s32 func_080CA7A4(u16 entry, u8 selector);
extern u32 func_080CCD50(u16 index, u8 selector);
/* The predicates return u8 and func_0812E6A4 u16, and func_0812F0E4 takes s8
 * coordinates, as most merged callers declare them: the ROM narrows each
 * result (lsls #24 at 0x080C3FDC, 0x080C3846, 0x080C3852 and the shared
 * 0x080C4754; lsls/lsrs #16 at 0x080C3428) and loads x and y with ldrsb
 * (0x080C3432, 0x080C3438).  Where the definitions of 080CD974, 080CDA1C,
 * 080CDAF4, 080CDC44, 080CDC74, 0812E6A4 and 0812F0E4 still say otherwise,
 * each can be retyped and stays identical. */
extern u8 func_080CD8CC(const void *object);
extern u8 func_080CD8E4(const void *object);
extern u8 func_080CD8FC(const void *object);
extern u8 func_080CD914(const void *object);
extern u8 func_080CD92C(const void *object);
extern u8 func_080CD944(const void *object);
extern u8 func_080CD95C(const void *object);
extern u8 func_080CD974(const void *object);
extern u8 func_080CD98C(const void *object);
extern u8 func_080CD9BC(const void *object);
extern u8 func_080CD9EC(const void *object);
extern u8 func_080CDA1C(const void *object);
extern u8 func_080CDA34(const void *object);
extern u8 func_080CDA4C(const void *object);
extern u8 func_080CDA64(const void *object);
extern u8 func_080CDA94(const void *object);
extern u8 func_080CDAAC(const void *object);
extern u8 func_080CDAC4(const void *object);
extern u8 func_080CDADC(const void *object);
extern u8 func_080CDAF4(const void *object);
extern u8 func_080CDB0C(const void *object);
extern u8 func_080CDB24(const void *object);
extern u8 func_080CDB3C(const void *object);
extern u8 func_080CDB54(const void *object);
extern u8 func_080CDB6C(const void *object);
extern u8 func_080CDB84(const void *object);
extern u8 func_080CDB9C(const void *object);
extern u8 func_080CDBB4(const void *object);
extern u8 func_080CDBE4(const void *object);
extern u8 func_080CDBFC(const void *object);
extern u8 func_080CDC14(const void *object);
extern u8 func_080CDC2C(const void *object);
extern u8 func_080CDC44(const void *object);
extern u8 func_080CDC5C(const void *object);
extern u8 func_080CDC74(const void *object);
extern u8 func_080CDC8C(const void *object);
extern void func_080CDD88(void *object, u8 enabled);
extern s32 func_0812E368(const void *object);
extern u16 func_0812E6A4(const Unit *unit);
extern s16 func_0812ED98(const void *unit, u16 entry);
extern u8 func_0812EE98(void *unit, u16 entry);
extern u8 func_0812EED0(void *unit, u16 entry);
extern s32 func_0812F0D8(const void *object, u16 *entries);
extern u8 func_0812F0E4(const Unit *unit, s8 column, s8 row);
extern u8 func_0812F154(const void *unit);
extern u8 func_0812F1DC(u16 chance);
extern u8 func_08131030(const void *unit);
extern u8 func_08133A58(Unit *unit, u32 record_index);
extern void func_08133BB4(Unit *unit, u16 effect);
extern u8 func_081341BC(const Unit *source, const Unit *target);
extern s32 func_081342A8(u16 *list, const Unit *unit);
extern s32 func_081342B4(u16 *list, const Unit *unit);
extern s32 func_081342C0(u16 *list, const Unit *unit);

/* A percentile roll: at most 10 on the unit itself, at most 49 on another.
 * The ROM has 43 inlined copies, one per use, and no out-of-line one; each
 * forms its 0 or 1 after both rolls and only then tests it (for example
 * 0x080C37E8-0x080C3822), the shape of tile_is_open in src/08024AD8.c.
 * Cases 15/50 and 59 end alike, so agbcc lets the first share the second's
 * self-roll arm and 0 or 1 (bl at 0x080C3A00 into 0x080C426A). */
static inline u8 ai_roll(Unit *actor, Unit *target)
{
    if (actor == target ? (s16)((s16)func_08002804() % 101) > 10
                        : (s16)((s16)func_08002804() % 101) > 49)
        return 0;
    return 1;
}

/* Whether func_080C13C8 picks an action for the unit.  Its 0 or 1 is formed
 * and tested again: effect 16 branches into the 0 and 1 of the roll at
 * 0x080C4298 and 0x080C429C (0x080C3A36, 0x080C3A3A). */
static inline u8 chooses_action(Unit *unit)
{
    if (!func_080C13C8(unit))
        return 0;
    return 1;
}

u8 func_080C32C0(Unit *actor, Unit *target, AiAction *action, u8 check_cost)
{
    u16 weapons[2];
    s32 chance;
    u8 healing;
    s16 power;
    s32 i;

    if (action->flags & 1)
        return 0;
    if (action->flags & 2)
        return 0;
    if (action->id == 0x109 && !func_080C8240(actor) && !func_080C8260(actor))
        return 0;
    if (check_cost) {
        u16 cost;

        if (!func_080CCD50(action->id, 0x13))
            return 0;
        cost = func_0812ED98(actor, action->id);
        if ((s16)(actor->unknown_1C - cost) < 0)
            return 0;
    }
    if (action->id != 0) {
        const AbilityRecord *record = &data_0855187C[action->id];

        if (record->unknown_19 == 2
            && (u32)func_080C7EA4(target, 0x13) < (u32)func_080C7EA4(target, 0x14) >> 1)
            return 0;
    }
    if (actor == target) {
        if (func_080CDB54(target))
            return 0;
        if (func_080CDB6C(target))
            return 0;
    }
    if (func_080CDB54(actor) && action->power < 0)
        return 0;
    if (func_080CCD50(action->id, 0x12) && func_0812F154(target) && action->power < 0)
        return 0;

    chance = action->chance;
    power = action->power;
    healing = power < 0;
    /* The ROM tests healing after each half (0x080C33F2-0x080C33F8 and
     * 0x080C3404-0x080C340C), so the first half, always true, is kept. */
    if ((power >= 0 || healing) && (func_081341BC(actor, target) || healing)) {
        u16 identifier;

        if (!healing && action->unknown_0E <= 0x1D)
            return 0;
        identifier = func_0812E6A4(target);
        if (!func_0812F0E4(target, target->x, target->y))
            identifier = 0;
        if (action->id != 0 && func_080CCD50(action->id, 0x11))
            identifier = 0;
        switch (identifier) {
        case 4:
            if (action->id != 0 && func_080CCD50(action->id, 0x1B))
                return 0;
            break;
        case 5:
            if (action->id == 0)
                return 0;
            break;
        case 6:
            if (action->id == 0 || func_080CCD50(action->id, 3)) {
                u16 type;

                func_0812F0D8(actor, weapons);
                type = func_0812EE98(actor, weapons[0]);
                if (type == 13 || type == 14)
                    return 0;
            }
            break;
        case 9:
            if (action->id == 0) {
                u16 items[2];
                u16 type;

                func_0812F0D8(actor, items);
                type = func_0812EE98(actor, items[0]);
                if (type == 13 || type == 14)
                    return 0;
            }
            break;
        case 7:
        case 8:
        case 10:
            if (action->id == 0) {
                u16 items[2];
                u16 type;

                func_0812F0D8(actor, items);
                type = func_0812EED0(actor, items[0]);
                if (identifier == 7 && type <= 1)
                    return 0;
                if (type <= 2)
                    chance >>= 1;
                if (healing == 1) /* cmp r6, #1 at 0x080C353E */
                    return 0;
            }
            break;
        case 11:
            if (action->id != 0 && func_080CCD50(action->id, 0x1A)) {
                if (func_0812ED98(target, action->id) <= (u32)func_080C7EA4(target, 0x15))
                    chance >>= 1;
            }
            break;
        }
        if (action->id != 0 && func_0812F154(target) && func_080CCD50(action->id, 0x12))
            return 0;
    }

    if (!func_0812F1DC(chance))
        return 0;

    for (i = 0; i < action->effect_count; i++) {
        u8 saved;
        u8 allowed;

        if (action->effects[i] == 0)
            continue;
        saved = func_080CD8FC(target);
        func_080CDD88(target, 0);
        allowed = func_08133A58(target, action->effects[i]);
        func_080CDD88(target, saved);
        if (!allowed)
            continue;

        switch (action->effects[i]) {
        case 1:
            if (func_0812E368(target) && target->unknown_D0 > 499)
                return 1;
            break;
        case 2:
            if (func_0812E368(target) && target->unknown_D0 <= 699)
                return 1;
            break;
        case 3:
            if (ai_roll(actor, target)
                && (!func_080CDBE4(target) || !func_080CDC14(target)
                    || !func_080CDC44(target) || !func_080CDC74(target)))
                return 1;
            break;
        case 5:
        case 18:
        case 26:
        case 39:
        case 40:
        case 44:
        case 68:
        case 81:
            return 1;
        case 7:
            if ((u32)func_080C7EA4(target, 0x26) > 1)
                return 1;
            break;
        case 8: {
            u16 *list = func_08022840(0x50);
            s32 count;
            s32 j;
            u8 found;

            count = func_081342A8(list, target);
            count += func_081342B4(list + count, target);
            count += func_081342C0(list + count, target);
            found = 0;
            for (j = 0; j < count; j++) {
                if (func_080CCD50(list[j], 2)) {
                    found = 1;
                    break;
                }
            }
            func_08022854(list);
            if (!found)
                break;
            if (func_080C7EA4(target, 0x15))
                return 1;
            break;
        }
        case 9: {
            s16 points = func_080C7EA4(target, 0x15);
            s16 limit = (u32)func_080C7EA4(target, 0x16) / 3;

            if (limit == 0)
                break;
            if (points <= limit)
                return 1;
            break;
        }
        case 10:
            if (ai_roll(actor, target) && !func_080CD8FC(target))
                return 1;
            break;
        case 11:
        case 53:
        case 54:
        case 58:
        case 79: {
            Unit *copy = func_08022840(sizeof(Unit));
            u8 changed;

            data_0836D4BC[0](copy, target, sizeof(Unit));
            func_08133BB4(copy, action->effects[i]);
            if (target->status[0] == copy->status[0] && target->status[1] == copy->status[1])
                changed = 0;
            else
                changed = 1;
            func_08022854(copy);
            return changed;
        }
        case 12:
            if (ai_roll(actor, target) && !func_080CD95C(target))
                return 1;
            break;
        case 13:
            if (func_080CD95C(target) == 1)
                return 1;
            break;
        case 15:
        case 50:
            if (ai_roll(actor, target))
                return 1;
            break;
        case 16:
            if (actor == target && chooses_action(target))
                return 1;
            break;
        case 17:
            if (ai_roll(actor, target) && !func_080CDA1C(target))
                return 1;
            break;
        case 19:
            if (ai_roll(actor, target) && !func_080CDADC(target))
                return 1;
            break;
        case 20:
            if (ai_roll(actor, target) && !func_080CDA34(target))
                return 1;
            break;
        case 4:
        case 6:
        case 21:
            if (action->power > 0)
                return 1;
            break;
        case 22:
            if (ai_roll(actor, target) && !func_080CDB9C(target))
                return 1;
            break;
        case 23:
            if (func_080CDB9C(target) == 1)
                return 1;
            break;
        case 24:
            if (ai_roll(actor, target) && !func_080CDB84(target))
                return 1;
            break;
        case 25:
            if (func_080CDB84(target) == 1)
                return 1;
            break;
        case 27:
            if (ai_roll(actor, target) && !func_080CD944(target))
                return 1;
            break;
        case 28:
            if (ai_roll(actor, target)) {
                if (func_080CDAAC(target) == 1) {
                    if (!func_080CDADC(target))
                        return 1;
                } else {
                    if (!func_080CDAC4(target))
                        return 1;
                }
            }
            break;
        case 29:
            if (!func_080CDB9C(target) || !func_080CDB84(target) || !func_080CD98C(target)
                || !func_080CD944(target) || func_080C7EA4(target, 0x13) != 1)
                return 1;
            break;
        case 30:
            if (!func_080CDB9C(target) || !func_080CDB84(target) || !func_080CDAC4(target)
                || !func_080CDADC(target))
                return 1;
            break;
        case 31:
            if (ai_roll(actor, target) && !func_080CD8E4(target))
                return 1;
            break;
        case 32:
            if (ai_roll(actor, target) && !func_080CD914(target))
                return 1;
            break;
        case 33:
            if (ai_roll(actor, target) && !func_080CD8CC(target))
                return 1;
            break;
        case 35:
            if (ai_roll(actor, target) && !func_080CD98C(target))
                return 1;
            break;
        case 36:
            if (func_080CD98C(target) == 1)
                return 1;
            break;
        case 37:
            if (ai_roll(actor, target) && !func_080CDA64(target))
                return 1;
            break;
        case 38:
        {
            s32 hp;
            s32 limit;

            if (action->power >= 0)
                return 0;
            hp = func_080C7EA4(target, 0x13);
            limit = (u32)func_080C7EA4(target, 0x14) / 3;
            if (hp <= limit)
                return 1;
            return 0;
        }
        case 41:
            if (ai_roll(actor, target)) {
                if (!func_080CDB6C(target))
                    return 1;
                if (!func_080CDB54(target))
                    return 1;
            }
            break;
        case 42:
            if (ai_roll(actor, target) && !func_080CDA94(target))
                return 1;
            break;
        case 43:
            if (ai_roll(actor, target)
                && (!func_080CDAC4(target) || !func_080CD98C(target) || !func_080CDB54(target)
                    || !func_080CDB3C(target) || !func_080CD95C(target) || !func_080CD974(target)
                    || !func_080CDB24(target)))
                return 1;
            break;
        case 45:
            if (ai_roll(actor, target) && !func_080CDB24(target))
                return 1;
            break;
        case 46:
            if (ai_roll(actor, target) && !func_080CD92C(target))
                return 1;
            break;
        case 47:
            if (func_080CD92C(target) == 1)
                return 1;
            break;
        case 48:
            if (ai_roll(actor, target) && (!func_080CDC5C(target) || !func_080CDC8C(target)))
                return 1;
            break;
        case 49: {
            s32 slot;

            for (slot = 0; slot < 5; slot++) {
                u32 type = func_080CA7A4(func_080C7EA4(target, 0x1D + slot), 3);

                switch (type) {
                case 0x18:
                case 0x19:
                case 0x1A:
                    return 1;
                }
            }
            break;
        }
        case 51:
            if (ai_roll(actor, target) && !func_080CDAC4(target))
                return 1;
            break;
        case 52:
            if (ai_roll(actor, target) && !func_080CDAAC(target))
                return 1;
            break;
        case 55:
            if (ai_roll(actor, target) && !func_080CDA4C(target)) {
                s32 hp = func_080C7EA4(target, 0x13);
                s32 limit = (u32)func_080C7EA4(target, 0x14) / 3;

                if (hp <= limit)
                    return 1;
            }
            break;
        case 56:
            if (ai_roll(actor, target) && !func_080CDB3C(target))
                return 1;
            break;
        case 57:
            if (func_080CDB3C(target) == 1)
                return 1;
            break;
        case 59:
            if (ai_roll(actor, target))
                return 1;
            break;
        case 60:
            if (ai_roll(actor, target) && !func_080CD9BC(target))
                return 1;
            break;
        case 61:
            if (ai_roll(actor, target) && !func_080CD974(target))
                return 1;
            break;
        case 62:
            if (ai_roll(actor, target) && func_080CD974(target) == 1)
                return 1;
            break;
        case 63:
            if (ai_roll(actor, target) && !(func_080C7EA4(target, 0x1B) & 0x800)
                && !func_08131030(target))
                return 1;
            break;
        case 64:
            if (func_08131030(target) == 1)
                return 1;
            break;
        case 65:
        case 66:
        case 67:
            if (ai_roll(actor, target) && func_0812F0D8(target, weapons) > 0)
                return 1;
            break;
        case 69:
            if (ai_roll(actor, target) && !func_080CDBFC(target))
                return 1;
            break;
        case 70:
            if (ai_roll(actor, target) && !func_080CD9EC(target))
                return 1;
            break;
        case 71:
            if (ai_roll(actor, target) && !func_080CDBB4(target))
                return 1;
            break;
        case 72:
            if (ai_roll(actor, target) && !func_080CDC5C(target))
                return 1;
            break;
        case 73:
            if (ai_roll(actor, target) && !func_080CDC44(target))
                return 1;
            break;
        case 75:
            if ((u32)func_080C7EA4(target, 0x13) > 1)
                return 1;
            break;
        case 76:
            if (ai_roll(actor, target) && !func_080CDC2C(target))
                return 1;
            break;
        case 77:
            if (ai_roll(actor, target) && !func_080CDC8C(target))
                return 1;
            break;
        case 78:
            if (ai_roll(actor, target) && !func_080CDC74(target))
                return 1;
            break;
        case 80:
            if (ai_roll(actor, target)) {
                if (!func_080CDB54(target))
                    return 1;
                if (!func_080CDB6C(target))
                    return 1;
            }
            break;
        case 82:
            if (ai_roll(actor, target) && !func_080CDB0C(target))
                return 1;
            break;
        case 83:
            if (ai_roll(actor, target) && !func_080CDAF4(target))
                return 1;
            break;
        case 92:
            if (g_state_02000000.unknown_3C33 && !func_080C832C(target))
                return 1;
            break;
        }
    }
    return 0;
}
