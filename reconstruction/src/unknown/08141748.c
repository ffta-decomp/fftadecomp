#include "ffta/unsigned_types.h"
struct SequenceContext;
extern u8 gContextGate;
extern u16 gTrackedContextState;
extern struct SequenceContext gFixedContext;
extern void ApplyContextRequest(struct SequenceContext *context, u32 request);

void ResetTrackedContextState(u32 request_word)
    __asm__("CoreFrontier_00141748");
void ResetTrackedContextState(u32 request_word)
{
    u16 request = request_word;
    if (gContextGate & 1) {
        ApplyContextRequest(&gFixedContext, request);
        /* The tracked-state reset follows the real helper's effects. */
        gTrackedContextState = 0xffff;
    }
}
