#include "ffta/unsigned_types.h"
struct DmaRequest;
struct EffectSurfaceConfig { u8 unaccessed0[20]; u32 destination; };
extern struct EffectSurfaceConfig gEffectSurfaceConfig;
extern struct DmaRequest gEffectClearRequest;
extern void QueueDmaFixedSource16(struct DmaRequest *, u16 value, u32 destination, u16 count);

void QueueEffectSurfaceClear(void)
{
    QueueDmaFixedSource16(&gEffectClearRequest, 0,
                          gEffectSurfaceConfig.destination, 1024);
}
