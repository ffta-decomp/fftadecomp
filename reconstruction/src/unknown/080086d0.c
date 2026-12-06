/* Original fixed-point interpolation: preserve signed64 comparisons, wrapping operations, and helper call order. */
typedef long long s64;
extern s64 RetailCall_08142a20(s64, s64);
extern s64 RetailCall_08142280(s64, s64);
s64 CoreContinuation_000086D0(s64 x, int count, const s64 *keys, const s64 *values, const s64 *slopes)
{
    int lower = 0, upper = count - 1;
    s64 offset, intervalWidth, slopeDeltaProduct, slopeDeltaRatio, slopeCorrection, cubicTerm, linearTerm, slopeBegin, slopeEnd, valueBegin, twiceSlopeBegin;
    s64 valueEnd;
    while (lower < upper) {
        int middle = (lower + upper) >> 1;
        if (x > keys[middle]) lower = middle + 1;
        else upper = middle;
    }
    if (lower > 0)lower--;
    intervalWidth = keys[lower + 1] - keys[lower];
    offset = x - keys[lower];
    slopeBegin = slopes[lower];
    slopeEnd = slopes[lower + 1];
    valueBegin = values[lower];
    valueEnd = values[lower + 1];
    slopeDeltaProduct = RetailCall_08142a20(slopeEnd - slopeBegin, offset);
    slopeDeltaRatio = RetailCall_08142280((slopeDeltaProduct >> 16) << 16, intervalWidth);
    twiceSlopeBegin = slopeBegin + slopeBegin;
    cubicTerm = RetailCall_08142a20(slopeBegin + twiceSlopeBegin + slopeDeltaRatio, offset) >> 16;
    linearTerm = RetailCall_08142280((valueEnd - valueBegin) << 16, intervalWidth);
    slopeCorrection = RetailCall_08142a20(twiceSlopeBegin + slopeEnd, intervalWidth) >> 16;
    return (RetailCall_08142a20(cubicTerm + (linearTerm - slopeCorrection), offset) >> 16) + valueBegin;
}
