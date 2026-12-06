#include "ffta/unsigned_types.h"
struct ActiveTextContextPrefix {u8 unknown[36];u16 value36;};
extern struct ActiveTextContextPrefix *gActiveTextContext;
void SetActiveTextContextValue36(u32) asm("CoreFrontier_00013428");
void SetActiveTextContextValue36(u32 value)
{
    gActiveTextContext->value36=(u16)value;
}
