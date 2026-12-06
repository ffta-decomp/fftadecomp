/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/080DC12C.c
 * Original SHA-256: e7fd72818a3c0b7880e1f020607c1897e662b5aadc4c760afa1811372c47ad71
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct Group Group;
typedef struct {
    u8 unknown_00[8];
    s16 x;
    s16 y;
    s16 z;
} PositionState;

extern u32 func_080DD4B4(Group *group, u8 index);
extern u8 func_080DB838(const PositionState *state);
extern u8 func_080DB8AC(const PositionState *state);
extern void func_0801C918(s16 x, s16 y, s16 z, s16 *screen_x,
                         s16 *screen_y, s16 *depth);
extern int func_080D8B28(s16 x, s16 y);

/* 0x080DC12C..0x080DC1A4: 120 complete bytes. */
u8 func_080DC12C(Group *group, u8 index, u8 mode)
{
    const PositionState *state = (const PositionState *)func_080DD4B4(group, index);
    s16 projected[3];
    u8 result = 0;

    switch (mode) {
    case 0:
        result = func_080DB838(state);
        break;
    case 1: {
        s16 *screen_y = &projected[1];
        s16 *depth = &projected[2];

        func_0801C918(state->x, state->y, state->z, &projected[0], screen_y, depth);
        result = func_080D8B28((s16)(projected[0] - 120), (s16)(*screen_y - 96));
        break;
    }
    case 2:
        result = func_080DB8AC(state);
        break;
    }
    return result;
}
