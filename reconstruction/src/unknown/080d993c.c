#include "ffta/unsigned_types.h"
struct ModeEvent { u32 opaque[5]; u16 first, second, third; };
typedef char EventBytes[(sizeof(struct ModeEvent)==28)?1:-1];
extern void ModeChildCallback(void);
extern void *CreateSceneTask(void (*callback)(void),u32 work_size,const struct ModeEvent *event,void *parent);
void *CreateAuthoredModeChild(u8 first,u8 second,u8 third,void *parent)
{
    struct ModeEvent event;
    event.first=first;
    event.second=second;
    event.third=third;
    return CreateSceneTask(ModeChildCallback,12,&event,parent);
}
