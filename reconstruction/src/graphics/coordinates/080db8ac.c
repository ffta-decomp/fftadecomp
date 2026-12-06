#include "abi/symbolized/080db8ac.h"

/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080DB8AC/080DB8AC.c
 * Git blob d07db0ecb70723f36b8489fd9338042a91a393e4.
 * Upstream source adaptation; ordinary unchanged-body control retained in trial9.
 */
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080DB8AC/080DB8AC.c; original notices retained, no additional license grant. */

enum {
    POSITION_BOUNDS_HALF_WIDTH = 16,
    POSITION_BOUNDS_TOP_EXTENT = 32,
    POSITION_BOUNDS_BOTTOM_EXTENT = 8,
    POSITION_RECENTER_X = 120,
    POSITION_RECENTER_Y = 96,
};

extern const u8 PositionViewportBoundsBytes[] __asm__("data_083955A0");

typedef struct {
    u8 unknown_00[8];
    s16 world_x;
    s16 height;
    s16 world_y;
} PositionState;

extern void ProjectPositionToScreen(s16 x, s16 y, s16 z, s16 *screen_x,
                          s16 *screen_y)
    __asm__("func_0801C984");
extern void ProjectPositionWithDepth(s16 x, s16 y, s16 z, s16 *first,
                          s16 *second, s16 *third)
    __asm__("func_0801C918");
extern u8 TestProjectedRectangleBounds(const s16 *rectangle, const void *bounds,
                       s32 first, s32 second)
    __asm__("func_080D8604");
extern u8 RequestFixedPositionTransition(s16 x, s16 y)
    __asm__("func_080D8B28");

/* This is the actual second-stage operation, not an identity accessor.
 * Old agbcc's RTL inliner substitutes readonly address parameters using
 * EXPAND_SUM. Verify that this preserves the original late R3 address and
 * fresh post-call halfword observation; no new executable helper may remain. */
static inline s16 *ProjectPositionAndKeepYOutput(
    const PositionState * const state,
    u16 * const projected_x,
    u8 *projected_cursor)
{
    s16 *saved_y = (s16 *)projected_cursor;
    projected_cursor += sizeof(*saved_y);
    ProjectPositionWithDepth(state->world_x, state->height, state->world_y,
                 (s16 *)projected_x, saved_y, (s16 *)projected_cursor);
    return saved_y;
}

/* 0x080DB8AC..0x080DB942: 150 complete bytes, including one literal word. */
u8 RequestPositionRecenterIfOutsideBounds(const PositionState *state)
    __asm__("RemainingBand43_000DB8AC");

u8 RequestPositionRecenterIfOutsideBounds(const PositionState *state)
{
    register const void *bounds = (const void *)PositionViewportBoundsBytes;
    s16 screen[2];
    /* Actual projected X, Y and depth halfword outputs. */
    struct { u16 x, y, depth; } __attribute__((packed, aligned(2))) projected;
    s16 rectangle[4];
    u32 status;
    register s16 *rectangle_out=rectangle;
    register s16 *screen_y_out=&screen[1];
    /* Native DB8B2..DB8B8 defines these three actual call-crossing
     * quantities before coordinate extraction. Arrays retain real layout. */

    ProjectPositionToScreen(state->world_x, state->height, state->world_y, &screen[0], screen_y_out);
    rectangle_out[0] = screen[0] - POSITION_BOUNDS_HALF_WIDTH;
    rectangle_out[2] = screen[0] + POSITION_BOUNDS_HALF_WIDTH;
    rectangle_out[1] = *screen_y_out - POSITION_BOUNDS_TOP_EXTENT;
    rectangle_out[3] = *screen_y_out + POSITION_BOUNDS_BOTTOM_EXTENT;
    if (!TestProjectedRectangleBounds(rectangle_out, bounds, 0, 0))
        goto recenter;
    status=0;
    goto done;
recenter:
    {
        s16 *projected_y_out = ProjectPositionAndKeepYOutput(
            state, (u16 *)&projected,
            (u8 *)&projected + sizeof(projected.x));
        status = RequestFixedPositionTransition((s16)(projected.x - POSITION_RECENTER_X),
                              (s16)(*projected_y_out - POSITION_RECENTER_Y));
    }

done:
    return status;
}
