#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08008480.c; SHA256 6f13f78dd06b4c71e17ae8775696c6dccab8f952c9226595afc1cb632c1826a2; original notices retained. */

enum { FIXED16_FRACTION_BITS = 16, SPLINE_UNSUPPORTED_MAX_COUNT = 2 };

typedef signed long long s64;

/* Complete [0x08008480, 0x080086CE): 590 bytes, 287 instructions.
 * The 16.16 fixed-point twin of func_08007270 (src/08007270.c): the same
 * natural cubic spline setup, on s64 instead of double.  The s64 products
 * and quotients are the runtime calls __muldi3 (func_08142A20) and
 * __divdi3 (func_08142280). */
void SolveFixed16NaturalSplineCoefficients(s32 knot_count, const s64 *knot_positions, const s64 *knot_values,
                   s64 *spline_coefficients, s64 *scratch) __asm__("func_08008480");

void SolveFixed16NaturalSplineCoefficients(s32 knot_count, const s64 *knot_positions, const s64 *knot_values,
                   s64 *spline_coefficients, s64 *scratch)
{
    s64 *interval_widths;
    s64 *secants_and_diagonal;
    s32 i;

    if (knot_count <= SPLINE_UNSUPPORTED_MAX_COUNT) {
        for (;;)
            ;
    }

    interval_widths = scratch;
    secants_and_diagonal = scratch + knot_count;
    spline_coefficients[0] = 0;
    spline_coefficients[knot_count - 1] = 0;

    for (i = 0; i < knot_count - 1; i++) {
        interval_widths[i] = knot_positions[i + 1] - knot_positions[i];
        secants_and_diagonal[i + 1] = ((knot_values[i + 1] - knot_values[i]) << FIXED16_FRACTION_BITS) / interval_widths[i];
    }

    /* coefficients[0] and coefficients[count - 1] were just zeroed, but the
     * ROM reloads them and forms both boundary products (__muldi3 at
     * 0x08008534 and 0x08008642), as func_08007270 does with doubles. */
    spline_coefficients[1] = secants_and_diagonal[2] - secants_and_diagonal[1]
                      - (interval_widths[0] * spline_coefficients[0] >> FIXED16_FRACTION_BITS);
    secants_and_diagonal[1] = (knot_positions[2] - knot_positions[0]) << 1;

    for (i = 1; i < knot_count - 2; i++) {
        s64 ratio = (interval_widths[i] << FIXED16_FRACTION_BITS) / secants_and_diagonal[i];

        spline_coefficients[i + 1] = secants_and_diagonal[i + 2] - secants_and_diagonal[i + 1]
                              - (spline_coefficients[i] * ratio >> FIXED16_FRACTION_BITS);
        secants_and_diagonal[i + 1] = ((knot_positions[i + 2] - knot_positions[i]) << 1)
                          - (interval_widths[i] * ratio >> FIXED16_FRACTION_BITS);
    }

    spline_coefficients[knot_count - 2] -= interval_widths[knot_count - 2] * spline_coefficients[knot_count - 1] >> FIXED16_FRACTION_BITS;
    for (i = knot_count - 2; i > 0; i--)
        spline_coefficients[i] = ((spline_coefficients[i] - (interval_widths[i] * spline_coefficients[i + 1] >> FIXED16_FRACTION_BITS))
                           << FIXED16_FRACTION_BITS) / secants_and_diagonal[i];
}
