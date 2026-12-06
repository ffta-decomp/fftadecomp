#ifndef FFTA_TEXT_RECORD_CALLBACKS_H
#define FFTA_TEXT_RECORD_CALLBACKS_H

#include "ffta/unsigned_types.h"

u32 WriteFirstMatchedTextRecord(u8 *destination) __asm__("func_08018E20");
u32 WriteCurrentContextIndexedText(u8 *destination) __asm__("func_08018E94");
u32 WriteMissionRequiredItemContentText(u8 *destination, u8 code)
    __asm__("func_08018EB4");

#endif
