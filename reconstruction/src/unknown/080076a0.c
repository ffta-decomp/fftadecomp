#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080076A0.c; SHA256 4fbdc7fba14794d344336dc424e000a5733ff0d873d729908b2a3213a005c8d3; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct LineState {
    s32 x;
    s32 y;
    s32 endX;
    s32 endY;
    s32 stepX;
    s32 stepY;
    s32 deltaX;
    s32 deltaY;
    s32 accumulator;
    s32 error;
    s32 remaining;
} LineState;

/* Target: complete [0x080076A0, 0x080076F4), 84 bytes, 42 instructions. */
void func_080076A0(LineState *state)
{
    if (state->remaining > 0) {
        state->remaining--;
        state->y += state->stepY;
        state->accumulator += state->deltaX;
        while (state->accumulator >= state->deltaY) {
            state->x += state->stepX;
            state->accumulator -= state->deltaY;
        }
        if (state->error > 0 && state->accumulator >= state->error) {
            state->accumulator -= state->deltaY;
            state->x += state->stepX;
        }
    }
}
