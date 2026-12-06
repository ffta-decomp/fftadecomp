#include "ffta/unsigned_types.h"
struct EffectResponseContext { void *actor; void *target; u8 unknown_08[4]; u16 action; u8 unknown_0E[24]; u16 flags; };
u32 CalculateUnitEffectResponse(void *actor, void *target, u32 action, u32 mode) __asm__("RetailCall_08130150");
