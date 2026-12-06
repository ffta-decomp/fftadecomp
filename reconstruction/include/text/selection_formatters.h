#ifndef FFTA_TEXT_SELECTION_FORMATTERS_H
#define FFTA_TEXT_SELECTION_FORMATTERS_H
#include "ffta/unsigned_types.h"
int WriteSelectedRecordFlagListText(u8 *destination, u8 code)
    __asm__("func_0801984C");
u32 WriteDecodedItemTextWithWidthPrefix(u8 *destination, u8 field)
    __asm__("func_080199EC");
#endif
