#include "ffta/unsigned_types.h"
struct PairEvent { u32 opaque00, word4, word8, opaque12[2]; u16 first, second; u32 opaque24; };
typedef char EventBytes[(sizeof(struct PairEvent)==28)?1:-1];
typedef u32 (*SceneCallback)(void *,void *,void *);
extern u32 PairChildCallback(void *,void *,void *);
extern void *CurrentTaskGroup;
extern void *CreateGroupTask(void *group,SceneCallback callback,u32 work_size,const struct PairEvent *event,void *parent);
void *CreateAuthoredPairChild(u8 first,u8 second,u32 word4,u32 word8,void *parent)
{
    struct PairEvent event;
    event.first=first;
    event.second=second;
    event.word4=word4;
    event.word8=word8;
    return CreateGroupTask(CurrentTaskGroup,PairChildCallback,2068,&event,parent);
}
