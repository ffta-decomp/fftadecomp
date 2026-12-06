#define ADDRESS_080FDB99 0x080fdb99

#include "ffta/unsigned_types.h"
struct EffectEvent {u32 unknown0;void *record;u32 parameter;u32 unknown12,unknown16;u16 first,second;u32 unknown24;};
extern unsigned TestRecordEffectGate(void *);
extern void *CreateEffectTask(void *,u16,const struct EffectEvent *,void *);
void *CreateRecordEffectContinuation(void *record,u8 first,u8 second,u32 parameter,void *parent) {
 struct EffectEvent event;
 if((u8)TestRecordEffectGate(record)) return 0;
 event.first=first;
 event.second=second;
 event.record=record;
 event.parameter=parameter;
 return CreateEffectTask((void *)ADDRESS_080FDB99,84,&event,parent);
}
