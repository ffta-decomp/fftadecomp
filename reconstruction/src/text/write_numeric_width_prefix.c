typedef signed char s8;
#include "ffta/unsigned_types.h"

enum {
    TEXT_CONTROL_MARKER = 0x40,
    TEXT_CONTROL_SUBTRACT_WIDTH = 0x3C,
    TEXT_CONTROL_ADD_WIDTH = 0x3E,
};
u16 WriteNumericPrefix(u8 *output, s8 value)
{
    int magnitude;

    if (value == 0)
        return 0;

    /* These are text tokens, not ASCII sign characters. */
    output[0] = TEXT_CONTROL_MARKER;
    output[1] = value < 0 ? TEXT_CONTROL_SUBTRACT_WIDTH : TEXT_CONTROL_ADD_WIDTH;
    magnitude = (s8)(u8)value;
    if (magnitude < 0)
        magnitude = -magnitude;
    output[2] = (u8)magnitude;
    return 3;
}
