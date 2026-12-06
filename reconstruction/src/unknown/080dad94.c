#include "ffta/unsigned_types.h"
struct WindowEvent { u32 opaque[5]; u16 x, y, mode; };
typedef char EventBytes[(sizeof(struct WindowEvent)==28)?1:-1];
extern void WindowChildCallback(void);
extern void *CreateSceneTask(void (*callback)(void),u32 work_size,const struct WindowEvent *event,void *parent);
void *CreateAuthoredWindowChild(u32 x,u32 y,u8 mode,void *parent)
{
    struct WindowEvent event;
    event.x=x;
    event.y=y;
    event.mode=mode;
    return CreateSceneTask(WindowChildCallback,20,&event,parent);
}
