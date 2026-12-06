#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef struct {u16 kind;u8 untouched[26];} EventPacket;
extern u8 *gOwner ;
extern u32 GetSelection(void *,int) ;
extern u8 *GetChildData(void *) ;
extern void SendChildEvent(void *,const EventPacket *) ;
void PublishSelectedMenuContent(u8 *object) ;
void PublishSelectedMenuContent(u8 *object) {
 EventPacket packet;
 register u8 *owner =gOwner;
 register u32 offset ;
 void *content;
 u8 *child;
 offset=4*(u32)(u16)GetSelection(object+60,(s8)object[109]);

 owner+=32;
 owner+=offset;

 content=*(void **)owner;
 child=GetChildData(*(void **)(object+12));
 *(void **)(child+0x108c)=content;
 packet.kind=258;
 SendChildEvent(*(void **)(object+12),&packet);
}
