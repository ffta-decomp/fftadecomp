#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/0809FDC0/0809FDC0.c; original notices retained, no additional license grant. */

// Complete [0x0809FDC0, 0x0809FEEE): 302 bytes.
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unknown_06;
    s16 step_divisor;
    u16 offset_x;
    u16 offset_y;
    s16 zero_quotient_limit;
} ProjectedPointFollowState;

extern void ReadCurrentCoordinates(s16 *x, s16 *y) __asm__("func_0801E6F0");
extern void ProjectBattlePoint(s16 x, s16 y, s16 z, s16 *screen_x, s16 *screen_y,
                          s16 *depth) __asm__("func_0801C918");
extern u16 BiosArcTan2(s16 horizontal, s16 vertical) __asm__("func_08141860");
extern s16 ReadCosine8Q8(u8 angle) __asm__("func_08007A60");
extern s32 ReadSine8Q8(u8 angle) __asm__("func_08007A4C");
extern void SetCurrentCoordinates(s16 x, s16 y) __asm__("func_0801E5E0");

u32 MoveCurrentCoordinatesTowardProjectedPoint(ProjectedPointFollowState *state) __asm__("func_0809FDC0");
u32 MoveCurrentCoordinatesTowardProjectedPoint(ProjectedPointFollowState *state)
{
    int quotient;
    u32 angle;
    int dx;
    s16 origin[3];
    int dy;
    s16 *p = origin;
    s16 screen[3];

    ReadCurrentCoordinates(p, &origin[1]);
    ProjectBattlePoint(state->x, state->y, state->z, &screen[0], &screen[1], &screen[2]);
    screen[0] += state->offset_x;
    screen[1] += state->offset_y;
    dx = screen[0] - origin[0];
    dy = screen[1] - p[1];
    angle = BiosArcTan2(dx, dy) >> 8;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    if (dx >= dy)
        dy = dx;
    dx = ReadCosine8Q8(angle) * dy >> 8;
    dy = (s16)ReadSine8Q8(angle) * dy >> 8;
    if (dx == 0 && dy == 0)
        return 0;
    if (dx != 0) {
        quotient = dx / state->step_divisor;
        if (quotient == 0) {
            if ((dx < 0 ? -dx : dx) > state->zero_quotient_limit)
                dx = (dx / (dx < 0 ? -dx : dx)) * state->zero_quotient_limit;
        } else {
            dx = quotient;
        }
    }
    if (dy != 0) {
        quotient = dy / state->step_divisor;
        if (quotient == 0) {
            if ((dy < 0 ? -dy : dy) > state->zero_quotient_limit)
                dy = (dy / (dy < 0 ? -dy : dy)) * state->zero_quotient_limit;
        } else {
            dy = quotient;
        }
    }
    SetCurrentCoordinates(origin[0] + dx, origin[1] + dy);
    return 1;
}
