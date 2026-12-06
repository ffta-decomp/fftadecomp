#define ADDRESS_0811EB29 0x0811eb29

#include "ffta/unsigned_types.h"
struct Event28 { u32 opaque0[5]; u16 mode; u16 opaque22[3]; };
extern u32 CreateSceneTask(void *,u32,struct Event28 *,void *) __asm__("CreateSceneTask");
u32 RemainingBand43_0011ECD0(u8 mode,void *parent)
{
    struct Event28 event;
    event.mode=mode;
    return CreateSceneTask((void *)ADDRESS_0811EB29,8,&event,parent);
}
