#ifndef FFTA_PACKED_KIND2_RESOURCE_H
#define FFTA_PACKED_KIND2_RESOURCE_H
#include "ffta/types.h"
struct PackedKind2ResourceHeader;
u32 CreateKind2ObjectFromPackedResource(const struct PackedKind2ResourceHeader *header,
    u16 index, s16 x, s16 y, s16 parameter_8,
    u8 parameter_9, u8 option_byte, u8 use_current_coordinate_offset)
    __asm__("func_080D5CC0");
#endif
