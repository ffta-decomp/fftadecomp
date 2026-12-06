/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080BE1F4.c
 * Git blob 7443d30e1237471656fc83962291083964e0c8be.
 * Original operations retained; evidence-backed local names preserve the same export.
 */
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080BE1F4.c; original notices retained, no additional license grant. */

/* Complete target [0x080BE1F4, 0x080BE3B8): 452 bytes, 216 instructions.
 * 02 bc 08 47 */

struct GridActionUnitView {
    u8 unknown00[0xF6];
    u8 x;
    u8 y;
};

struct GridActionActorView {
    struct GridActionUnitView *unit;
};

struct GridActionValueResult {
    u16 ability_id;
    u8 unknown02[10];
    s16 total_value;
    u8 unknown0E[3];
    u8 flags;
    u8 unknown12[2];
};

struct GridActionCandidateEntry {
    struct GridActionActorView *actor;
    struct GridActionValueResult actions[40];
    u16 count;
    u8 unknown326[2];
};

struct GridActionCandidateGroup {
    struct GridActionCandidateEntry entries[13];
    u16 count;
};

struct GridActionQueryContext {
    struct GridActionActorView *actor;
    u8 unknown04[4];
    u16 ability_id;
    u8 unknown0A[2];
    struct GridActionCandidateGroup *groups[2];
    u8 unknown14[6];
    u16 parameter;
    u8 unknown1C[12];
    u8 invert_value_sign;
    u8 unknown29[0x1EF];
    u8 mode;
};

typedef struct {
    struct GridActionUnitView *unit;
    u8 x;
    u8 y;
    u8 end_x;
    u8 end_y;
    u16 ability_id;
    u16 equipment_id;
} GridActionRangeRequest;

struct GridActionTile {
    u8 x;
    u8 y;
    u8 height;
    u8 unknown03;
};

extern u8 BattleActionTargetIsEligible(struct GridActionUnitView *first,
                        struct GridActionUnitView *second, u16 ability_id) __asm__("func_080C48A4");
extern int CollectBattleRangeTiles(GridActionRangeRequest *request, u8 direction, u8 mode,
                         struct GridActionTile *output) __asm__("func_080B4A1C");
extern s32 ContainsBattlePoint(const struct GridActionTile *positions, s32 count,
                         s8 x, s8 y) __asm__("func_080B7EA0");
extern void RejectBattleGridSlot(s32 *grid, u8 column, u8 row) __asm__("func_080BDC98");
extern s32 UpdateBattleGridEntry(void *grid, u8 x, u8 y, u8 low, u8 high, u8 type,
                         s16 amount, u8 replace, u8 matchNibbles) __asm__("func_080BDD7C");

/* FindCandidateEntryAtTile and FindAbilityValueResult retain the original operations of the
 * helpers in src/080BE5F4.c.  Inlined at 0x080BE220-0x080BE26A and
 * 0x080BE304-0x080BE332. */
static inline struct GridActionCandidateEntry *FindCandidateEntryAtTile(struct GridActionCandidateGroup *group,
                                                  u8 x, u8 y)
{
    s32 i;

    for (i = 0; i < group->count; i++) {
        if (group->entries[i].actor->unit->x == x &&
            group->entries[i].actor->unit->y == y)
            return &group->entries[i];
    }
    return 0;
}

static inline struct GridActionValueResult *FindAbilityValueResult(struct GridActionCandidateEntry *entry,
                                                 u16 ability_id)
{
    s32 i;

    for (i = 0; i < entry->count; i++) {
        if (entry->actions[i].ability_id == ability_id)
            return &entry->actions[i];
    }
    return 0;
}

/* x and y are not narrowed on entry: the caller passes plain ldrb values
 * (0x080BEB3E, 0x080BEB42) and the u8 narrowing comes at FindCandidateEntryAtTile's
 * parameters (0x080BE218-0x080BE21E), after equipment_id and side. */
s32 UpdateCandidateActionTileGrid(struct GridActionQueryContext *context, s32 *grid,
                  struct GridActionCandidateGroup *group, s32 x, s32 y, u16 equipment_id,
                  u8 side, struct GridActionTile *positions) __asm__("CoreRegion30_000BE1F4");
s32 UpdateCandidateActionTileGrid(struct GridActionQueryContext *context, s32 *grid,
                  struct GridActionCandidateGroup *group, s32 x, s32 y, u16 equipment_id,
                  u8 side, struct GridActionTile *positions)
{
    GridActionRangeRequest request;
    struct GridActionCandidateEntry *entry;
    struct GridActionValueResult *record;
    s32 count;
    s32 i;
    s16 total_value;

    entry = FindCandidateEntryAtTile(group, x, y);
    if (entry == 0)
        return 0;
    if (!BattleActionTargetIsEligible(context->actor->unit, entry->actor->unit,
                       context->ability_id))
        return 0;

    request.unit = context->actor->unit;
    request.ability_id = context->ability_id;
    request.equipment_id = equipment_id;
    request.x = entry->actor->unit->x;
    request.y = entry->actor->unit->y;
    request.end_x = request.x;
    request.end_y = request.y;
    count = CollectBattleRangeTiles(&request, 0, 1, positions);
    if (!ContainsBattlePoint(positions, count, entry->actor->unit->x,
                       entry->actor->unit->y)) {
        positions[count].x = entry->actor->unit->x;
        positions[count].y = entry->actor->unit->y;
        count++;
    }
    if (count <= 0)
        return 0;

    record = FindAbilityValueResult(entry, context->ability_id);
    total_value = -1;
    if (record) {
        total_value = record->total_value;
        if (record->flags & 1)
            return 0;
        if (context->invert_value_sign)
            total_value = -total_value;
        if (side == 1)
            total_value = -total_value;
    }

    for (i = 0; i < count; i++) {
        if (total_value < 0)
            RejectBattleGridSlot(grid, positions[i].x, positions[i].y);
        else
            UpdateBattleGridEntry(grid, positions[i].x, positions[i].y, 0, 0, 0xFF, 1,
                          0, 0);
    }
    return 1;
}
