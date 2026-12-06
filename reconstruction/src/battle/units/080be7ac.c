#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/080BE7AC/080BE7AC.c; original notices retained, no additional license grant. */

/* Complete [0x080BE7AC, 0x080BE8E0): 308 bytes, 154 instructions.
 * bcd43608 */

typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

typedef struct {
    void *unit;
} Owner080BE7AC;

typedef struct {
    Owner080BE7AC *owner;
    u8 unknown_04[4];
    u16 action_id;
} Actor080BE7AC;

typedef struct {
    void *unit;
    s8 x;
    s8 y;
    s8 end_x;
    s8 end_y;
    u16 action_id;
    u16 equipment_id;
} RangeRequest;

/* Equipment output precedes query construction. Its five halfwords overlap
 * the later query at byte4 in the original stack allocation. */
typedef union {
    u16 equipment[5];
    struct {
        u16 first_items[2];
        RangeRequest query;
    } build;
} QueryStorage;
typedef char query_storage_size[(sizeof(QueryStorage) == 16) ? 1 : -1];
typedef char query_storage_offset[((u32)&((QueryStorage *)0)->build.query == 4) ? 1 : -1];

typedef struct {
    s8 x;
    s8 y;
    u8 unknown_02[2];
} Tile080BE7AC;

typedef struct {
    s8 x;
    s8 y;
    u8 unknown_02[2];
    s32 score;
} Result080BE7AC;

extern BufferCopier data_0836D4BC[];
extern s32 CollectBattleUnitEquipmentItems(const void *object, u16 *entries) __asm__("func_0812F0D8");
extern int CollectBattleRangeTiles(RangeRequest *request, u8 direction, u8 mode,
                         Tile080BE7AC *output) __asm__("func_080B4A1C");
extern s32 CountAcceptedBattleTileTargets(Actor080BE7AC *actor, s8 x, s8 y, s8 target_x,
                         s8 target_y, Tile080BE7AC *tiles) __asm__("func_080BE5F4");

s32 CollectRankedBattleTileCandidates(Actor080BE7AC *actor, u8 x, u8 y,
                                     Tile080BE7AC *tiles, Result080BE7AC *results) __asm__("func_080BE7AC");
s32 CollectRankedBattleTileCandidates(Actor080BE7AC *actor, u8 x, u8 y,
                                     Tile080BE7AC *tiles, Result080BE7AC *results)
{
    QueryStorage storage;
    RangeRequest *request;
    Result080BE7AC swap;
    s32 found;
    s32 total;
    s32 score;
    s32 i;
    s32 j;
    s32 last;

    found = 0;
    CollectBattleUnitEquipmentItems(actor->owner->unit, storage.equipment);
    request = &storage.build.query;
    ;
    storage.build.query.unit = actor->owner->unit;
    request->action_id = actor->action_id;
    request->equipment_id = storage.build.first_items[0];
    request->x = x;
    request->y = y;
    request->end_x = x;
    request->end_y = y;
    total = CollectBattleRangeTiles(request, 0, 1, tiles);
    if (total <= 0)
        return -1;

    for (i = 0; i < total; i++) {
        score = CountAcceptedBattleTileTargets(actor, tiles[i].x, tiles[i].y, x, y,
                              tiles + total);
        if (score > 0) {
            results[found].x = tiles[i].x;
            results[found].y = tiles[i].y;
            results[found].score = score;
            found++;
        }
    }

    /* The ROM keeps this test (cmp #1; ble at 0x080BE858) ahead of the
     * sort's own entry test (0x080BE864); both exits return found. */
    if (found <= 1)
        return found;

    last = found - 1;
    for (i = 0; i < last; i++) {
        for (j = i + 1; j < found; j++) {
            if (results[i].score < results[j].score) {
                data_0836D4BC[0](&swap, &results[i], sizeof(swap));
                data_0836D4BC[0](&results[i], &results[j], sizeof(swap));
                data_0836D4BC[0](&results[j], &swap, sizeof(swap));
            }
        }
    }
    return found;
}
