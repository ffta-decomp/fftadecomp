/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080BEAC8/080BEAC8.c
 * Git blob 08228555a0550215fcbbf17f7f06b2bd2ee3f84e.
 * Retained T19 adaptation with scalar OUT objects and bounded signed ABI.
 * Local case2 cursor-capture experiment retains the original HI comparison.
 */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/battle_position_search.h"

typedef struct {
    BattleUnit *owner;
    u8 unknown_04[0x324];
} GroupEntry;

typedef struct {
    GroupEntry entries[13];
    u16 count;
} Group;

typedef struct {
    void *unit;
    s8 x;
    s8 y;
    s8 end_x;
    s8 end_y;
    u16 first;
    u16 second;
} RangeRequest;

extern void *memcpy(void *destination, const void *source, unsigned long size);
extern s32 func_080BDF9C(PositionSearch *search);
extern s32 func_0812F0D8(const void *unit, u16 *entries);
extern s32 func_080BE1F4(PositionSearch *search, s32 *work, Group *group,
                        s32 x, s32 y, u16 second, u8 side, Position *positions);
extern s32 func_080BE3B8(PositionSearch *search, s8 x, s8 y);
extern s32 func_080B4A1C(RangeRequest *request, u8 direction, u8 mode, u32 *output);
extern s32 func_080BE8E0(PositionSearch *search, s8 x, s8 y, s8 target_x,
                        s8 target_y, u8 *best_x, u8 *best_y, const void *positions,
                        s32 count, Position *tiles);
/* Native call-site alias: x/y are proven0..15 here; callee takesLOW8. */
extern s32 func_080BE5F4_BoundedSigned(PositionSearch *search, s8 x, s8 y, s8 target_x,
                        s8 target_y, Position *positions);

/* Offsets within the public structure's unknown_18 byte array. */
enum {
    BEST_DISTANCE = 4,
    BEST_SCORE = 8,
    CURSOR_X = 12,
    CURSOR_Y = 13
};

static inline s32 read_best_distance(const PositionSearch *search)
{
    s32 value;
    memcpy(&value, search->unknown_18 + BEST_DISTANCE, sizeof(value));
    return value;
}

static inline void write_best_distance(PositionSearch *search, s32 value)
{
    memcpy(search->unknown_18 + BEST_DISTANCE, &value, sizeof(value));
}

static inline s32 read_best_score(const PositionSearch *search)
{
    s32 value;
    memcpy(&value, search->unknown_18 + BEST_SCORE, sizeof(value));
    return value;
}

static inline void write_best_score(PositionSearch *search, s32 value)
{
    memcpy(search->unknown_18 + BEST_SCORE, &value, sizeof(value));
}

static inline u8 *tile_at(u8 *map, s8 x, s8 y)
{
    return map + (y << 4) + x;
}

static inline u8 tile_is_open(u8 *map, s8 x, s8 y)
{
    if (x < 0 || y < 0 || x > 15 || y > 15 || (*tile_at(map, x, y) & 0x80)) {
        return 0;
    }
    return 1;
}

static inline u8 tile_is_candidate(u8 *map, s8 x, s8 y)
{
    if (x >= 0 && y >= 0 && x <= 15 && y <= 15 &&
        (*tile_at(map, x, y) & ~0x80) == 2) {
        return 1;
    }
    return 0;
}

static inline s32 score_position(PositionSearch *search, s8 x, s8 y,
                                 u8 *end_x, u8 *end_y, Position *positions)
{
    RangeRequest request;
    u16 entries[2];
    s32 count;

    func_0812F0D8(search->actor->unit, entries);
    request.unit = search->actor->unit;
    request.first = search->action;
    request.second = entries[0];
    request.x = x;
    request.y = y;
    request.end_x = x;
    request.end_y = y;
    count = func_080B4A1C(&request, 0, 0, (u32 *)positions);
    return func_080BE8E0(search, x, y, x, y, end_x, end_y, positions,
                         count, positions + count);
}

/* Self-targeted battle-position evaluator. A zero return finishes the search. */
u32 CoreRegion30_000BEAC8(PositionSearch *search, void *work)
{
    switch (search->status) {
    case 0:
    case 1:
        {
            Group *group;
            u16 entries[2];
            s32 i;

            if (!(u8)func_080BDF9C(search))
                return 0;
            group = search->status == 0 ? search->group : search->other_group;
            func_0812F0D8(search->actor->unit, entries);
            for (i = 0; i < group->count; i++) {
                BattleUnit *owner = group->entries[i].owner;
                if (owner != search->target)
                    func_080BE1F4(search, work, group, owner->unit->x, owner->unit->y,
                                  entries[0], search->status != 0, search->positions);
            }
            if (search->status == 1) {
                search->status = 2;
                write_best_distance(search, (-2147483647 - 1));
                write_best_score(search, -1);
            } else {
                search->status = 1;
            }
        }
        break;
    case 2:
        {
            s32 scanning;
            u32 cursor_next;
            register s32 scan_flag_work asm("r0");
            /* Native R0 definitions feed the private stack scan flag. */
            /* The initialized private scan cell is the actual stored constant.
             * Later post-call zero retains its distinct working R0 lifetime. */
            scanning = 1;
            do {
                register s32 allow asm("r4");
                register u32 flags_byte asm("r1");
                /* Original four-instruction byte read. Cursor address C remains
                 * unchanged, including case2/case3 loop invariant sharing. */
                asm volatile ("mov r3, #134\n\t"
                              "lsl r3, r3, #2\n\t"
                              "add r0, %1, r3\n\t"
                              "ldrb %0, [r0]"
                              : "=l"(flags_byte)
                              : "r"(search), "m"(*search)
                              : "r0", "r3", "cc");
                if (flags_byte & 4) {
                    PositionedUnit *unit = search->actor->unit;
                    register u32 actor_position asm("r0");
                    /* Native pair load precedes the Boolean result definition. */
                    actor_position = *(u16 *)&unit->x;
                    asm("" : : "r"(actor_position));
                    {
                        register u32 cursor_position asm("r1");
                        /* Native aligned pair read, actual R1 output. */
                        asm volatile ("mov %0, #0\n\t"
                                      "ldrh %1, [%2, #36]"
                                      : "=&l"(allow), "=l"(cursor_position)
                                      : "r"(search), "m"(*search)
                                      : "cc");
                        if (actor_position == cursor_position)
                            allow = 1;
                    }
                } else {
                    allow = 1;
                }
                if (tile_is_candidate(search->map, search->unknown_18[CURSOR_X],
                                      search->unknown_18[CURSOR_Y]) &&
                    allow && tile_is_open(search->map, search->unknown_18[CURSOR_X],
                                          search->unknown_18[CURSOR_Y])) {
                    s32 distance;
                    distance = func_080BE3B8(search, search->unknown_18[CURSOR_X],
                                             search->unknown_18[CURSOR_Y]);
                    scan_flag_work = 0;
                    asm("" : "+r"(scan_flag_work));
                    scanning = scan_flag_work;
                    if (read_best_distance(search) < distance) {
                        u8 end_x;
                        u8 end_y;
                        s32 score;
                        end_x = search->unknown_18[CURSOR_X];
                        end_y = search->unknown_18[CURSOR_Y];
                        score = score_position(search, search->unknown_18[CURSOR_X],
                                               search->unknown_18[CURSOR_Y], &end_x,
                                               &end_y, search->positions);
                        if (score > read_best_score(search)) {
                            search->has_position = 1;
                            search->start_x = search->unknown_18[CURSOR_X];
                            search->start_y = search->unknown_18[CURSOR_Y];
                            search->end_x = end_x;
                            search->end_y = end_y;
                            write_best_distance(search, distance);
                            write_best_score(search, score);
                        }
                    }
                }
                cursor_next = search->unknown_18[CURSOR_X] + 1;
                search->unknown_18[CURSOR_X] = cursor_next;
                if ((u8)cursor_next > 15) {
                    search->unknown_18[CURSOR_X] = 0;
                    cursor_next = search->unknown_18[CURSOR_Y] + 1;
                    search->unknown_18[CURSOR_Y] = cursor_next;
                    if ((u8)cursor_next > 15) {
                        if (search->has_position == 1)
                            return 0;
                        search->status = 3;
                        search->unknown_18[CURSOR_X] = 0;
                        search->unknown_18[CURSOR_Y] = 0;
                        write_best_distance(search, (-2147483647 - 1));
                        return 1;
                    }
                }
            } while (scanning);
        }
        break;
    case 3:
        {
            u16 entries[2];
            s32 scanning;
            u32 cursor_next;
            func_0812F0D8(search->actor->unit, entries);
            /* This pass retains its scan flag at 080BEF08. The grid-end branch returns directly. */
            scanning = 1;
            do {
                s32 allow;
                if (search->flags & 4) {
                    PositionedUnit *unit = search->actor->unit;
                    register u32 actor_position asm("r0");
                    /* Native pair load precedes the Boolean result definition. */
                    actor_position = *(u16 *)&unit->x;
                    asm("" : : "r"(actor_position));
                    allow = actor_position ==
                            *(u16 *)(search->unknown_18 + CURSOR_X);
                } else {
                    allow = 1;
                }
                if (tile_is_candidate(search->map, search->unknown_18[CURSOR_X],
                                      search->unknown_18[CURSOR_Y]) &&
                    allow && tile_is_open(search->map, search->unknown_18[CURSOR_X],
                                          search->unknown_18[CURSOR_Y])) {
                    if (func_080BE5F4_BoundedSigned(search, search->unknown_18[CURSOR_X],
                                     search->unknown_18[CURSOR_Y], search->unknown_18[CURSOR_X],
                                     search->unknown_18[CURSOR_Y], search->positions) >= 0) {
                        s32 distance = func_080BE3B8(search, search->unknown_18[CURSOR_X],
                                             search->unknown_18[CURSOR_Y]);
                        if (read_best_distance(search) < distance) {
                            write_best_distance(search, distance);
                            search->has_position = 1;
                            search->start_x = search->unknown_18[CURSOR_X];
                            search->start_y = search->unknown_18[CURSOR_Y];
                            search->end_x = search->unknown_18[CURSOR_X];
                            search->end_y = search->unknown_18[CURSOR_Y];
                        }
                    }
                }
                cursor_next = search->unknown_18[CURSOR_X] + 1;
                search->unknown_18[CURSOR_X] = cursor_next;
                if ((u8)cursor_next > 15) {
                    search->unknown_18[CURSOR_X] = 0;
                    cursor_next = search->unknown_18[CURSOR_Y] + 1;
                    search->unknown_18[CURSOR_Y] = cursor_next;
                    if ((u8)cursor_next > 15) {
                        search->status = 3;
                        search->unknown_18[CURSOR_X] = 0;
                        search->unknown_18[CURSOR_Y] = 0;
                        write_best_distance(search, 0);
                        return 0;
                    }
                }
            } while (scanning);
        }
    }
    return 1;
}
