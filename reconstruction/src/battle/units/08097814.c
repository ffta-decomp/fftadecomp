#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/08097814/08097814.c; original notices retained, no additional license grant. */

// Complete [0x08097814, 0x08097A02): 494 bytes.

typedef struct ListContext08097814 ListContext08097814;
typedef struct ListNode08097814 ListNode08097814;

typedef struct {
    u8 unknown_00[0xFC];
    u8 movement_mode;
    u8 terrain_movement_mode;
} Object08097814;

typedef struct {
    u8 unknown_00[0x10];
    ListContext08097814 *list;
} Owner08097814;

typedef struct {
    Object08097814 *object;
    u8 unknown_04[0x18];
    u8 flags;
    u8 unknown_1D[0x63];
    Owner08097814 *owner;
} Unit08097814;

typedef struct {
    void *context;
    Unit08097814 *unit;
} Pair08097814;

typedef s32 (*PairCallback08097814)(Unit08097814 *node, Pair08097814 *pair);

typedef struct {
    Pair08097814 *argument;
    PairCallback08097814 callback;
} Closure08097814;

extern u8 UnitField27HasBit12(const Object08097814 *object) __asm__("func_080C8298");
extern u8 UnitField27HasBit15(Object08097814 *object) __asm__("func_080C8240");
extern void VisitLinkedNodes(ListContext08097814 *context,
                          u32 (*callback)(ListNode08097814 *, void *),
                          Closure08097814 *closure) __asm__("func_080C7CC0");
extern u32 VisitListOwnerWord(ListNode08097814 *node, void *closure) __asm__("func_0809ABE8");
extern s32 MarkActorGridCell(Unit08097814 *node, Pair08097814 *pair) __asm__("func_0809779C");
extern u8 IsBattleGridCellPopulated(u8 x, u8 y) __asm__("func_0801CC7C");
extern u8 ReadMapCellPrimaryByte(u8 x, u8 y) __asm__("func_0801CC18");
extern u8 ReadBattleGridCellHighByte(u8 x, u8 y) __asm__("func_0801CD08");
extern void SetPathGridCell(void *, s16, s16, u32, u32, u32, u32, u32) __asm__("func_081491C0");

static inline void MarkOtherActorPathCells(Unit08097814 *unit, Pair08097814 *pair)
{
    Owner08097814 *owner = unit->owner;
    Closure08097814 closure;
    PairCallback08097814 callback = MarkActorGridCell;

    closure.argument = pair;
    closure.callback = callback;
    VisitLinkedNodes(owner->list, VisitListOwnerWord, &closure);
}

/* This caller retains all eight outgoing words; the selected path-cell
 * implementation consumes seven. Do not unify those site-specific prototypes. */
void ConfigureUnitPathGridForPosition(void *context, u16 x, u16 y,
                                      void *argument) __asm__("func_08097814");
void ConfigureUnitPathGridForPosition(void *context, u16 x, u16 y, void *argument)
{
    Unit08097814 *unit = argument;
    u8 column;
    u8 row;
    u8 height;
    u8 terrain;

    if ((s16)x < 0 || (s16)y < 0) {
        Pair08097814 pair;

        pair.unit = unit;
        pair.context = context;
        if (UnitField27HasBit12(unit->object)) {
            MarkOtherActorPathCells(unit, &pair);
        } else {
            Object08097814 *object = unit->object;

            if (object->movement_mode == 2)
                return;
            if (object->movement_mode == 3)
                return;
            if (unit->flags & 0x40)
                return;
            if (UnitField27HasBit15(object))
                MarkOtherActorPathCells(unit, &pair);
            else
                MarkOtherActorPathCells(unit, &pair);
        }
        return;
    }

    column = x;
    row = y;
    if (IsBattleGridCellPopulated(column, row) == 0) {
        if (unit->object->movement_mode == 3)
            SetPathGridCell(context, x, y, 1, 0, 1, 0, 0);
        else
            SetPathGridCell(context, x, y, 0, 0, 1, 0, 0);
        return;
    }

    height = ReadMapCellPrimaryByte(column, row);
    terrain = ReadBattleGridCellHighByte(column, row);
    if (((terrain & 1) && (u8)(unit->object->movement_mode - 2) > 1) || (u8)(terrain & 8)) {
        SetPathGridCell(context, x, y, 0, 0, 1, 0, 0);
        return;
    }
    if (terrain & 2) {
        switch (unit->object->terrain_movement_mode) {
        case 2:
            SetPathGridCell(context, x, y, 1, height - 1, 0, 0, 0);
            return;
        case 3:
        case 4:
            break;
        default:
            SetPathGridCell(context, x, y, 1, height, 1, 0, 0);
            return;
        }
    }
    if ((terrain & 4) && unit->object->terrain_movement_mode != 4)
        SetPathGridCell(context, x, y, 1, height, 1, 0, 0);
    else
        SetPathGridCell(context, x, y, 1, height, 0, 0, 0);
}
