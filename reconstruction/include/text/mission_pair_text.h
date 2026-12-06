#ifndef FFTA_MISSION_PAIR_TEXT_H
#define FFTA_MISSION_PAIR_TEXT_H
#include "ffta/unsigned_types.h"

u32 WriteSelectedMissionItemPairText(u8 *destination, u8 field) __asm__("func_080194E4");
u32 WriteSelectedMissionMappedBytePairText(void *display, u8 code) __asm__("func_08019574");
#endif
