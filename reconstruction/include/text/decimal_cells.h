#ifndef FFTA_DECIMAL_CELLS_H
#define FFTA_DECIMAL_CELLS_H
#include "ffta/unsigned_types.h"
/* Width and style use their low bytes; each output cell spans 64 bytes. */
void RenderFixedWidthDecimalCells(void *context, u8 *output, u32 number,
    u32 width_input, u32 style_input) __asm__("CoreDependency29_0002979C");
#endif
