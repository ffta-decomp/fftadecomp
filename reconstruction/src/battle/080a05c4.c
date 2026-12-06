/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080A05C4.c
 * Original SHA-256: 4b44dce4602a4a96cc2af6940095d54794cc62e50e7be7f3bfe11082d46bcb69
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// 0x080A05C4..0x080A0852: complete 654-byte target (327 instructions).

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_06[2];
} BattleLinePosition;

typedef struct {
    s16 x;
    s16 y;
    u8 unknown_04[0x10];
} BattleLineRaster;

typedef struct {
    BattleLineRaster vertical;
    BattleLineRaster planar;
    s16 difference_x;
    s16 vertical_extent;
    s16 difference_z;
    s16 planar_extent;
    BattleLinePosition start;
    BattleLinePosition end;
} BattleLineTraceState;

typedef struct {
    void *unit;
    u8 unknown_04[4];
    s16 x;
    u8 unknown_0a[2];
    s16 z;
} BattleLineActorView;

typedef struct {
    u8 unknown_00[0x80];
    void *context;
} BattleLineOwnerView;

extern void InitializeProjectedLineSegment(BattleLineTraceState *state, const BattleLinePosition *start,
                          const BattleLinePosition *end) __asm__("func_080A04E8");
extern s32 StepLineRaster(BattleLineRaster *projection) __asm__("func_080A7FE8");
extern u8 ReadMapCellPrimaryByte(u8 column, u8 row) __asm__("func_0801CC18");
extern BattleLineActorView *FindBattleActorAtUnitCoordinates(void *owner, s8 x, s8 z) __asm__("func_08099644");
extern u8 BattleUnitPassesTurnStateGate(const void *unit) __asm__("func_0812E470");
extern u8 UnitField27HasBit12(const void *unit) __asm__("func_080C8298");
extern s32 ReadContentUnitCoordinateValue(BattleLineActorView *object, s8 x, s8 z) __asm__("func_08099C1C");

static inline void StepBattleLineTrace(BattleLineTraceState *state)
{
    if (state->planar_extent >= state->vertical_extent) {
        StepLineRaster(&state->planar);
        StepLineRaster(&state->vertical);
    } else if (StepLineRaster(&state->vertical)) {
        StepLineRaster(&state->planar);
    }
    state->start.x = state->planar.x;
    state->start.z = state->planar.y;
    state->start.y = state->vertical.y;
}

BattleLineActorView *TraceBattleLineUntilContact(BattleLineOwnerView *owner, const BattleLinePosition *start,
                           const BattleLinePosition *end, BattleLinePosition *out) __asm__("func_080A05C4");
BattleLineActorView *TraceBattleLineUntilContact(BattleLineOwnerView *owner, const BattleLinePosition *start,
                           const BattleLinePosition *end, BattleLinePosition *out)
{
    BattleLineTraceState path;
    BattleLinePosition from;
    BattleLinePosition to;
    BattleLinePosition cell;
    BattleLinePosition current;
    BattleLinePosition target;
    BattleLinePosition previous;
    s32 height;
    s32 floor;
    BattleLineActorView *object;
    s32 dx;
    s32 dz;
    /* A literal 12 is canonicalised to `dz <= 11` (cmp #11/ble); the ROM
       compares against 12 (cmp #12/blt), so the bound is a variable. */
    s32 range = 12;

    object = 0;
    floor = -1;
    height = 0;
    previous.z = -1;
    previous.y = -1;
    previous.x = -1;
    from.x = start->x >> 2;
    from.y = start->y >> 2;
    from.z = start->z >> 2;
    to.x = end->x >> 2;
    to.y = end->y >> 2;
    to.z = end->z >> 2;
    InitializeProjectedLineSegment(&path, &from, &to);
    target.x = path.end.x << 2;
    target.y = path.end.y << 2;
    target.z = path.end.z << 2;

    while (1) {
        current.x = path.start.x << 2;
        current.y = path.start.y << 2;
        current.z = path.start.z << 2;
        cell.x = current.x >> 5;
        cell.y = current.y >> 4;
        cell.z = current.z >> 5;
        if (cell.x != previous.x || cell.z != previous.z) {
            previous.x = cell.x;
            previous.z = cell.z;
            previous.y = ReadMapCellPrimaryByte(previous.x, previous.z);
            floor = previous.y << 4;
            object = FindBattleActorAtUnitCoordinates(owner->context, previous.x, previous.z);
            if (object != 0
                && (!BattleUnitPassesTurnStateGate(object->unit)
                    || UnitField27HasBit12(object->unit)))
                object = 0;
            if (object == (BattleLineActorView *)owner || object == 0)
                object = 0;
            else
                height = ReadContentUnitCoordinateValue(object, previous.x, previous.z) << 4;
        }
        if (object != 0 && height <= current.y && height + 0x30 > current.y) {
            dx = object->x - current.x;
            if (dx < 0)
                dx = -dx;
            dz = object->z - current.z;
            if (dz < 0)
                dz = -dz;
            if (dx >= dz)
                dz = dx;
            /* A literal `dz < 12` is folded to `<= 11` (cmp #11; ble); the ROM
             * compares against 12 (cmp #12; blt), so the bound was a named
             * value, not a literal.  080A0DEC has the same test. */
            if (dz < range)
                break;
        }
        if (floor > current.y)
            break;
        if (current.x == target.x && current.y == target.y
            && current.z == target.z)
            break;
        StepBattleLineTrace(&path);
    }
    *out = current;
    return object;
}
