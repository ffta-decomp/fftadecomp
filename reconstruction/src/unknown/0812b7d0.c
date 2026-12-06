#include "ffta/unsigned_types.h"
extern u32 CreateSceneGroup(void (*callback)(void), u32 bytes, void *event, void *parent);
extern void SceneOpcode5CCallback(void);
void StartSceneOpcode5C(u8 *context, u32 value) asm("Remaining38_0012B7D0");
void StartSceneOpcode5C(u8 *context, u32 value)
{
    u32 event[7];
    event[1] = (u32)context;
    ((u16 *)event)[10] = value;
    CreateSceneGroup(SceneOpcode5CCallback, 176, event, 0);
}
