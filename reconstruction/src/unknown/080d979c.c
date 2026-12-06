#include "ffta/unsigned_types.h"
struct ControlEvent { u32 opaque00; const void *record; u32 opaque08[3]; u16 first, second, third; };
typedef char EventBytes[(sizeof(struct ControlEvent)==28)?1:-1];
extern void ControlChildCallback(void);
extern void *CreateSceneTask(void (*callback)(void),u32 work_size,const struct ControlEvent *event,void *parent);
void *CreateAuthoredSequenceControlChild(u8 first,u8 second,u8 third,const void *record,void *parent)
{
    struct ControlEvent event;
    event.first=first;
    event.second=second;
    event.third=third;
    event.record=record;
    return CreateSceneTask(ControlChildCallback,364,&event,parent);
}
