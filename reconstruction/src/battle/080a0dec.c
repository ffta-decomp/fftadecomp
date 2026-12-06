/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080A0DEC.c
 * Original SHA-256: 53442a6d79b1979178c16601099254a705b905183b6cf2a9dfb5a37b130bcf1b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete [0x080A0DEC, 0x080A0FF0): 516 bytes, 242 instructions.

typedef struct {
    s16 x;
    s16 height;
    s16 y;
    s16 unknown_06;
} BattleMotionPosition;

typedef struct {
    u8 unknown_00[0xF6];
    u8 x;
    u8 y;
} BattleMotionUnitView;

typedef struct BattleMotionActorView BattleMotionActorView;
struct BattleMotionActorView {
    BattleMotionUnitView *unit;
    u8 unknown_04[0x7C];
    void *context;
};

typedef struct {
    u8 unknown_00[0x4C];
    s16 step;
} BattleMotionPathCursor;

extern s32 SampleBattleMotionStep(BattleMotionPathCursor *path, void *arg, s32 step,
                         BattleMotionPosition *out) __asm__("func_080A0D04");
extern u8 ReadMapCellPrimaryByte(u8 x, u8 y) __asm__("func_0801CC18");
extern BattleMotionActorView *FindBattleActorAtUnitCoordinates(void *context, s8 x, s8 y) __asm__("func_08099644");
extern u8 BattleUnitPassesTurnStateGate(BattleMotionUnitView *unit) __asm__("func_0812E470");
extern u8 UnitField27HasBit12(BattleMotionUnitView *unit) __asm__("func_080C8298");
extern s32 ReadContentUnitCoordinateValue(BattleMotionActorView *actor, s8 x, s8 y) __asm__("func_08099C1C");

s32 TraceBattleMotionUntilContact(BattleMotionPathCursor *path, BattleMotionActorView *self, void *arg,
                  s32 count, BattleMotionActorView **hit, BattleMotionPosition *out,
                  s32 ignore_contacts) __asm__("func_080A0DEC");
s32 TraceBattleMotionUntilContact(BattleMotionPathCursor *path, BattleMotionActorView *self, void *arg,
                  s32 count, BattleMotionActorView **hit, BattleMotionPosition *out,
                  s32 ignore_contacts)
{
    s32 i;
    s32 more;
    BattleMotionPosition pos;
    BattleMotionPosition tile;
    BattleMotionPosition last;
    BattleMotionPosition target;
    BattleMotionActorView *actor;
    s16 floor;
    s32 dx;
    s32 dy;
    s32 range;

    last.y = -1;
    last.height = -1;
    last.x = -1;
    actor = 0;
    floor = 0;
    /* A literal 12 is canonicalised to `dy <= 11` (cmp #11/ble); the ROM
       compares against 12 (cmp #12/blt), so the bound is a variable. */
    range = 12;

    for (i = 0; ; i++, path->step++) {
        if (i >= count)
            return -1;
        more = SampleBattleMotionStep(path, arg, path->step, &pos);
        tile.x = pos.x >> 5;
        tile.height = pos.height >> 4;
        tile.y = pos.y >> 5;
        if (tile.x != last.x || tile.y != last.y) {
            last = tile;
            last.height = ReadMapCellPrimaryByte(last.x, last.y);
            floor = last.height << 4;
            actor = FindBattleActorAtUnitCoordinates(self->context, last.x, last.y);
            if (actor != 0 && (!BattleUnitPassesTurnStateGate(actor->unit)
                               || UnitField27HasBit12(actor->unit)))
                actor = 0;
            if (actor == self || actor == 0) {
                actor = 0;
            } else {
                target.x = (actor->unit->x << 5) + 16;
                target.y = (actor->unit->y << 5) + 16;
                target.height = ReadContentUnitCoordinateValue(actor, last.x, last.y) << 4;
            }
        }
        if (!ignore_contacts) {
            if (actor != 0 && target.height <= pos.height
                && target.height + 0x30 > pos.height) {
                dx = target.x - pos.x;
                if (dx < 0)
                    dx = -dx;
                dy = target.y - pos.y;
                if (dy < 0)
                    dy = -dy;
                if (dx >= dy)
                    dy = dx;
                if (dy < range) {
                    *hit = actor;
                    break;
                }
            }
            if (pos.height <= floor)
                break;
        }
        if (!more)
            break;
    }
    *out = pos;
    return path->step + 1;
}
