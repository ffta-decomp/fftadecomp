#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080BFDB0.c; SHA256 ab6891e268a63f994acf54f49302d881bbf81281f70945fa57794582d7c50af4; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete [0x080BFDB0, 0x080C01CE): 1054 bytes, including literal pools. */

enum BattlePositionSearchFlag {
    BATTLE_POSITION_STOP_AFTER_FIRST_FACING = 1,
    BATTLE_POSITION_REQUIRE_ACTOR_TILE = 4
};

enum BattlePositionMapCode {
    BATTLE_POSITION_BLOCKED = 0x80,
    BATTLE_POSITION_CANDIDATE = 2
};

typedef struct {
    u8 unknown_00[0xF6];
    u8 x;
    u8 y;
    u8 direction;
} BattlePositionUnitView;

typedef struct {
    BattlePositionUnitView *unit;
} BattlePositionActorView;

typedef struct {
    void *unit;
    s8 x;
    s8 y;
    s8 end_x;
    s8 end_y;
    u16 ability_id;
    u16 equipment_id;
} BattlePositionRangeRequest;

typedef struct {
    u8 x;
    u8 y;
    u8 height;
    u8 unknown_03;
} BattlePositionTile;

typedef struct {
    BattlePositionActorView *actor;
    BattlePositionActorView *target;
    u16 ability_id;
    u16 unit_value;
    u8 unknown_0C[0x1A0];
    u8 start_x;
    u8 start_y;
    u8 end_x;
    u8 end_y;
    u8 direction;
    u8 has_position;
    u8 has_candidate;
    u8 candidate_x;
    u8 candidate_y;
    u8 candidate_end_x;
    u8 candidate_end_y;
    u8 unknown_1B7;
    u16 status;
    u8 unknown_1BA[0x4A];
    BattlePositionTile *positions;
    u8 unknown_208[4];
    s16 count;
    u8 unknown_20E[6];
    u8 *map;
    u8 flags;
} FacingBattlePositionSearch;

extern const s8 gBattleSearchFacingOffsets[] __asm__("data_08394658");
extern u8 BattleCandidatePassesTargetAndValueSign(FacingBattlePositionSearch *search) __asm__("func_080BDF9C");
extern s32 CollectBattleUnitEquipmentItems(const void *object, u16 *equipment_items) __asm__("func_0812F0D8");
extern u8 CheckBattleAbilityTargetEligibility(BattlePositionUnitView *actor, BattlePositionUnitView *target, u16 ability_id) __asm__("func_080C48A4");
extern u32 GetAbilityProperty(u16 ability_id, u8 selector) __asm__("func_080CCD50");
extern s32 CollectBattleRangeTiles(BattlePositionRangeRequest *request, s8 direction, u8 mode,
                         BattlePositionTile *output) __asm__("func_080B4A1C");
extern s32 ContainsBattlePoint(const BattlePositionTile *positions, s32 count, s8 x, s8 y) __asm__("func_080B7EA0");
extern s32 CountBattlePositionAcceptedTargets(FacingBattlePositionSearch *search, const BattlePositionTile *positions,
                         s32 count) __asm__("func_080BE494");
extern u32 AcceptBattlePositionOrRecordFallback(FacingBattlePositionSearch *search, s8 x1, s8 y1, s8 x2, s8 y2) __asm__("func_080BE074");
extern s32 ScoreBattlePointByGroupDistance(FacingBattlePositionSearch *search, s8 x, s8 y) __asm__("func_080BE3B8");

/* BattlePositionMapCell, BattlePositionIsOpen and BattlePositionIsCandidate are the helpers of
 * src/080BF5A4.c, character for character; inlined at 0x080BFF5E-0x080BFF9C
 * and 0x080C00CA-0x080C0106. */
static inline u8 *BattlePositionMapCell(u8 *map, s8 x, s8 y)
{
    return map + (y << 4) + x;
}

static inline u8 BattlePositionIsOpen(u8 *map, s8 x, s8 y)
{
    if (x < 0 || y < 0 || x > 15 || y > 15 || (*BattlePositionMapCell(map, x, y) & BATTLE_POSITION_BLOCKED)) {
        return 0;
    }
    return 1;
}

static inline u8 BattlePositionIsCandidate(u8 *map, s8 x, s8 y)
{
    if (x >= 0 && y >= 0 && x <= 15 && y <= 15 &&
        (*BattlePositionMapCell(map, x, y) & ~BATTLE_POSITION_BLOCKED) == BATTLE_POSITION_CANDIDATE) {
        return 1;
    }
    return 0;
}

u32 EvaluateFacingBattleActionPositions(FacingBattlePositionSearch *search) __asm__("func_080BFDB0");
u32 EvaluateFacingBattleActionPositions(FacingBattlePositionSearch *search)
{
    u16 equipment_items[2];
    BattlePositionRangeRequest request;
    s32 direction;
    u32 i;
    s32 j;
    s32 best_accepted_count;
    s32 best_distance_score;
    s32 fallback_accepted_count;
    s32 fallback_distance_score;
    u8 facing;
    BattlePositionTile *candidates;

    if (search->status == 0) {
        if (!BattleCandidatePassesTargetAndValueSign(search))
            return 0;
        if (!CollectBattleUnitEquipmentItems(search->actor->unit, equipment_items))
            equipment_items[0] = 0;
        if (!CheckBattleAbilityTargetEligibility(search->actor->unit, search->target->unit, search->ability_id))
            return 0;

        facing = search->actor->unit->direction;
        best_accepted_count = -1;
        best_distance_score = -2147483647 - 1;
        fallback_accepted_count = -1;
        fallback_distance_score = -2147483647 - 1;

        for (i = 0; i < 4; i++) {
            s32 back;

            direction = search->target->unit->direction + gBattleSearchFacingOffsets[i];
            if (direction < 0)
                direction += 4;
            if (direction > 3)
                direction -= 4;
            back = direction - 2;
            if (back < 0)
                back += 4;
            if (back > 3)
                back -= 4;

            request.unit = search->actor->unit;
            if (GetAbilityProperty(search->ability_id, 4) & 0x80)
                request.ability_id = 0;
            else
                request.ability_id = search->ability_id;
            request.equipment_id = equipment_items[0];
            request.x = search->target->unit->x;
            request.y = search->target->unit->y;
            request.end_x = request.x;
            request.end_y = request.y;
            search->count = CollectBattleRangeTiles(&request, back, 1, search->positions);
            if (search->count == 0)
                continue;

            candidates = &search->positions[search->count];
            for (j = 0; j < search->count; j++) {
                s32 count;
                s32 score;
                s32 distance;
                BattlePositionTile *path;

                request.unit = search->actor->unit;
                request.ability_id = search->ability_id;
                request.equipment_id = equipment_items[0];
                request.x = search->positions[j].x;
                request.y = search->positions[j].y;
                request.end_x = search->target->unit->x;
                request.end_y = search->target->unit->y;
                count = CollectBattleRangeTiles(&request, direction, 1, candidates);
                path = &candidates[count];
                if (!ContainsBattlePoint(candidates, count, search->target->unit->x,
                                   search->target->unit->y))
                    continue;
                if (!BattlePositionIsOpen(search->map, request.x, request.y))
                    continue;
                if ((search->flags & BATTLE_POSITION_REQUIRE_ACTOR_TILE) &&
                    (request.x != search->actor->unit->x ||
                     request.y != search->actor->unit->y))
                    continue;
                score = CountBattlePositionAcceptedTargets(search, candidates, count);
                if (score <= 0)
                    continue;

                request.unit = search->actor->unit;
                request.ability_id = search->ability_id;
                request.equipment_id = equipment_items[0];
                request.x = search->positions[j].x;
                request.y = search->positions[j].y;
                request.end_x = search->target->unit->x;
                request.end_y = search->target->unit->y;
                if (!ContainsBattlePoint(path, CollectBattleRangeTiles(&request, direction, 0, path),
                                   search->target->unit->x,
                                   search->target->unit->y))
                    continue;
                distance = ScoreBattlePointByGroupDistance(search, request.x, request.y);

                if (score >= fallback_accepted_count) {
                    /* The ROM keeps this test as a value: movs r0, #1 at 0x080C0066,
                     * movs r0, #0 at 0x080C0072, cmp r0, #0 at 0x080C0074. */
                    u8 better = 1;

                    if (score == fallback_accepted_count && distance <= fallback_distance_score)
                        better = 0;

                    if (better) {
                        u8 saved = search->has_candidate;

                        search->has_candidate = 0;
                        if (!AcceptBattlePositionOrRecordFallback(search, request.x, request.y,
                                           search->target->unit->x,
                                           search->target->unit->y)) {
                            if (!search->has_candidate) {
                                search->has_candidate = saved;
                                continue;
                            }
                            fallback_accepted_count = score;
                            fallback_distance_score = distance;
                            continue;
                        }
                    }
                    fallback_accepted_count = score;
                    fallback_distance_score = distance;
                }

                if (!BattlePositionIsCandidate(search->map, request.x, request.y))
                    continue;
                if (score < best_accepted_count)
                    continue;
                if (score == best_accepted_count && distance < best_distance_score)
                    continue;
                best_distance_score = distance;
                best_accepted_count = score;
                search->start_x = request.x;
                search->start_y = request.y;
                search->direction = direction;
                search->end_x = search->target->unit->x;
                search->end_y = search->target->unit->y;
                search->has_position = 1;
            }
            if ((search->flags & BATTLE_POSITION_STOP_AFTER_FIRST_FACING) && search->has_position)
                break;
        }

        search->actor->unit->direction = facing;
        return 0;
    }
    return 1;
}
