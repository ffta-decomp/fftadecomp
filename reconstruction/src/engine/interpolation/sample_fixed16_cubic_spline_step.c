#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit 2b966214e8b16e1c541392f81978f5be03a9c402; src/08008358.c; SHA256 36faf16ebcf0c4b2803d3e8c9f2d25b6f68d6a707ce4fbe18ccd51e163aa92a5; original notices retained. */

/* Complete [0x08008358, 0x08008480): 296 bytes, 139 instructions.
   One step of sampling the 16.16 fixed-point cubic spline of func_08007F9C
   (src/08007F9C.c) over the parameter range that func_080082EC
   (src/080082EC.c) sets up.  The double parameter is the agbcc runtime
   __floatsidf, __muldf3, __adddf3 and __fixdfdi (func_08142750); the s64
   products are __muldi3 (func_08142A20) and the stored samples __floatdidf
   (func_081428E4).
   The segment advances at most once per step, so a step may cross at most
   one node.  Nothing in this ROM calls the function: no BL, branch or
   pointer word reaches it. */

enum { SPLINE_FIXED_FRACTION_BITS = 16 };

typedef signed long long s64;

typedef struct {
    s64 parameter_fixed16;
    s64 value_fixed16;
    s64 linear;
    s64 quadratic;
    s64 cubic;
    s64 curvature;
    s64 lower;
    s64 upper;
    s64 right_hand_side;
    s64 diagonal;
} Fixed16CubicSplineNodeView;

typedef struct Fixed16SplineSamplingState {
    double *horizontal_output;
    double *vertical_output;
    s32 sample_index;
    s32 segment_index;
    s32 count;
    s32 sample_count;
    double parameter_start;
    double parameter_end;
    double parameter_increment;
} Fixed16SplineSamplingState;

s32 SampleFixed16CubicSplineStep(const Fixed16CubicSplineNodeView *nodes, Fixed16SplineSamplingState *state) __asm__("func_08008358");

s32 SampleFixed16CubicSplineStep(const Fixed16CubicSplineNodeView *nodes, Fixed16SplineSamplingState *state)
{
    s64 parameter_fixed16;
    s64 offset_fixed16;

    if (state->sample_index >= state->sample_count)
        return 0;

    parameter_fixed16 = state->parameter_start + state->parameter_increment * state->sample_index;
    state->horizontal_output[state->sample_index] = parameter_fixed16 >> SPLINE_FIXED_FRACTION_BITS;
    if (parameter_fixed16 >= nodes[state->segment_index + 1].parameter_fixed16)
        state->segment_index++;

    offset_fixed16 = parameter_fixed16 - nodes[state->segment_index].parameter_fixed16;
    /* The Horner evaluation is this one statement: the store address
       vertical + step * 8 is formed at 0x080083E4-0x080083F0, before the
       first __muldi3 at 0x080083FA (split through an s64 temporary, 279
       bytes differ). */
    state->vertical_output[state->sample_index] =
        ((((((nodes[state->segment_index].cubic * offset_fixed16 >> SPLINE_FIXED_FRACTION_BITS)
             + nodes[state->segment_index].quadratic) * offset_fixed16 >> SPLINE_FIXED_FRACTION_BITS)
           + nodes[state->segment_index].linear) * offset_fixed16 >> SPLINE_FIXED_FRACTION_BITS)
         + nodes[state->segment_index].value_fixed16) >> SPLINE_FIXED_FRACTION_BITS;

    /* The same test as on entry: the bge at 0x0800846A reaches the
       movs r0, #0 at 0x08008470 that the entry test branches to
       (`return state->step < state->steps;` differs in 255 bytes). */
    state->sample_index++;
    if (state->sample_index >= state->sample_count)
        return 0;
    return 1;
}
