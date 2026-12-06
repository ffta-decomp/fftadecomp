#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct NativePairCopyRequest;
struct NativePairLayer {u8 unknown00[16];u8 *buffer;};
typedef void (*NativePairClearFunction)(u8 *,s32);
extern NativePairClearFunction NativePairClear;
extern u8 NativeSelectionMemory[];
extern const u8 NativePairRecordTable[];
extern const u8 *const NativePairTextCatalog[];
extern u8 *NativePairWindowState;
extern u8 NativePairWindowScratch[];
extern struct NativePairLayer NativePairWindowLayer;
extern u8 *ResolveNativePairText(u32) asm("RetailCall_080cb4e0");
extern u32 RenderNativePairText(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
extern struct NativePairCopyRequest *TakeNativePairWindowRequest(void) asm("RetailCall_0802dfcc");
extern void QueueNativePairWindowCopy(struct NativePairCopyRequest *,u32,u32,u16) asm("RetailCall_08000adc");
extern void UpdateNativePairWindowObjects(void) asm("RetailCall_0802eb58");
void RenderSelectedNativePairRecord(void) asm("CoreFrontier_0002F100");
void RenderSelectedNativePairRecord(void)
{
    register const u8 *selection_base asm("r1")=NativeSelectionMemory;
    u8 *initial_state;
    u8 *queue_state;
    register struct NativePairLayer *queue_layer asm("r3");
    const u8 *record;
    u8 *buffer;
    u8 selector;
    s32 selection_offset;
    register const u8 *selection_byte asm("r0");
    struct NativePairCopyRequest *request;
    u8 *destination;
    asm("" : "+r"(selection_base));
    initial_state=NativePairWindowState;
    selection_offset=2*(s32)*(s16 *)(initial_state+12);
    selection_base += 0x1F3C;
    asm("" : "+r"(selection_base));
    selection_byte=(const u8 *)((u32)selection_offset+(u32)selection_base);
    asm("" : "+r"(selection_byte));
    record=NativePairRecordTable+16*(*selection_byte);
    buffer=NativePairWindowScratch+704*(initial_state[7]+initial_state[8]);
    selector=record[1];
    NativePairClear(buffer,704);
    if (selector!=0) {
        const u8 *text=ResolveNativePairText(selector);
        RenderNativePairText(NativePairWindowState+16,(u32)buffer,text,0,1);
    } else {
        RenderNativePairText(NativePairWindowState+16,(u32)buffer,NativePairTextCatalog[0],0,1);
    }
    request=TakeNativePairWindowRequest();
    queue_layer=&NativePairWindowLayer;
    asm("" : "+r"(queue_layer));
    queue_state=NativePairWindowState;
    destination=queue_layer->buffer+8640+704*(queue_state[7]+queue_state[8]);
    QueueNativePairWindowCopy(request,(u32)buffer,(u32)destination,176);
    UpdateNativePairWindowObjects();
}
