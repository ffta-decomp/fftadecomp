#define ADDRESS_08398A80 0x08398A80

#include "ffta/unsigned_types.h"
typedef struct { u16 counter, padding; void *child; } TimedChildWork;
extern void ReadLayers(u8 *, u8 *) __asm__("ReadLayers");
extern void *CreateTimedChild(u32,u32,u32,const void *,void *) __asm__("CreateTimedChild");
extern void ConfigureTimedChild(void *,u32,u32,u32) __asm__("ConfigureTimedChild");
extern void BeginChildClose(void *) __asm__("BeginChildClose");
extern void CloseChild(void *) __asm__("CloseChild");
extern void MarkScrollDirty(void) __asm__("MarkScrollDirty");
u32 RemainingBand43_000EA3E8(void *parent,u16 *phase,TimedChildWork *work)
{
    switch (*phase) {
    case 0:
        work->counter=90;
        break;
    case 256:
        if (work->counter && !--work->counter) {
            u8 first, second;
            u32 layer;
            u8 *firstValue;
            ReadLayers(&first,&second);
            firstValue=&first;
            __asm__("" : "+r" (firstValue));
            layer=second;
            if (layer>*firstValue) layer=*firstValue;
            work->child=CreateTimedChild(2,layer,0,(const void *)ADDRESS_08398A80,parent);
            ConfigureTimedChild(work->child,0,16,143);
            work->counter=210;
            ++*phase;
        }
        break;
    case 257:
        if (work->counter && !--work->counter) {
            BeginChildClose(work->child);
            ++*phase;
        }
        break;
    case 258:
        CloseChild(work->child);
        MarkScrollDirty();
        *phase=2;
        break;
    }
    return 0;
}
