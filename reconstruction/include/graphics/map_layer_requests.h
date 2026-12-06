#ifndef FFTA_MAP_LAYER_REQUESTS_H
#define FFTA_MAP_LAYER_REQUESTS_H
#include "ffta/unsigned_types.h"
u8 StartMapLayerRequestAtCurrentCamera(const u32 *table, const u32 *resources,
    u16 fade_frames, void *secondary_destination, void *primary_destination,
    u16 first, u16 last) __asm__("func_0801FEB8");
u8 StartSelectedMapLayerRequest(u16 fade_frames, void *secondary_destination,
    void *primary_destination) __asm__("func_080200C8");
u32 AdvanceMapLayerRequest(void) __asm__("func_0801F80C");
#endif
