#include "ffta/unsigned_types.h"
struct NativeLayerState {u8 unknown00[12];volatile u8 width,height;u8 unknown14[6];void *volatile map_base;};
extern struct NativeLayerState gSaveLayerA,gSaveLayerB,gSaveLayerC,gSaveLayerD;
extern u8 gSaveWindowScratch[];
extern const u8 gSaveWindowBankA[],gSaveWindowBankB[],gSaveWindowBankC[];
extern const u8 gSaveWindowPackedA[],gSaveWindowPackedB[],gSaveWindowPackedC[],gSaveWindowPackedD[];
extern u8 gSaveWindowVramA[],gSaveWindowVramB[],gSaveWindowVramC[],gSaveWindowVramD[],gSaveWindowVramE[],gSaveWindowVramF[],gSaveWindowVramG[];
extern void CopyNativeHalfwords(const void*,void*,u32) asm("RetailCall_0814186C");
extern u32 DecodeNativeResourceEntries(const void*,void*,u16,u16) asm("RetailCall_08005318");
extern u32 DecodeNativePackedBytes(void*,const void*) asm("RetailCall_0800543C");
extern void CopySaveRestoreSelectedResourcePair(void) asm("RetailCall_08137C4C");
void LoadSaveRestoreWindowAssets(void) asm("Remaining38_00137EC4");
void LoadSaveRestoreWindowAssets(void)
{
    u16 zero_a,zero_b,zero_c,zero_d;
    u8 *scratch=gSaveWindowScratch;
    {
        u16 *source=&zero_a;
        struct NativeLayerState *layer;
        void *destination;
        u32 width,height;
        *source=0;
        layer=&gSaveLayerA;
        destination=layer->map_base;
        width=layer->width;
        height=layer->height;
        asm("mul %0,%1" : "+l"(width) : "l"(height) : "cc");
        width|=0x01000000u;
        CopyNativeHalfwords(source,destination,width);
    }
    {
        u16 *source=&zero_b;
        struct NativeLayerState *layer;
        void *destination;
        u32 width,height;
        *source=0;
        layer=&gSaveLayerB;
        destination=layer->map_base;
        width=layer->width;
        height=layer->height;
        asm("mul %0,%1" : "+l"(height) : "l"(width) : "cc");
        height|=0x01000000u;
        CopyNativeHalfwords(source,destination,height);
    }
    {
        u16 *source=&zero_c;
        struct NativeLayerState *layer;
        void *destination;
        u32 width,height;
        *source=0;
        layer=&gSaveLayerC;
        destination=layer->map_base;
        width=layer->width;
        height=layer->height;
        asm("mul %0,%1" : "+l"(height) : "l"(width) : "cc");
        height|=0x01000000u;
        CopyNativeHalfwords(source,destination,height);
    }
    {
        u16 *source=&zero_d;
        struct NativeLayerState *layer;
        void *destination;
        u32 width,height;
        *source=0;
        layer=&gSaveLayerD;
        destination=layer->map_base;
        width=layer->width;
        height=layer->height;
        asm("mul %0,%1" : "+l"(height) : "l"(width) : "cc");
        height|=0x01000000u;
        CopyNativeHalfwords(source,destination,height);
    }
    DecodeNativeResourceEntries(gSaveWindowBankA,scratch,0,0);
    CopyNativeHalfwords(scratch,gSaveWindowVramA,0x520);
    DecodeNativeResourceEntries(gSaveWindowBankB,scratch,0,0);
    CopyNativeHalfwords(scratch,gSaveWindowVramB,0x420);
    DecodeNativePackedBytes(scratch,gSaveWindowPackedA);
    CopyNativeHalfwords(scratch,gSaveWindowVramC,0xE30);
    DecodeNativePackedBytes(scratch,gSaveWindowPackedB);
    CopyNativeHalfwords(scratch,gSaveWindowVramD,0x340);
    DecodeNativeResourceEntries(gSaveWindowBankC,scratch,0,0);
    CopyNativeHalfwords(scratch,gSaveWindowVramE,0x80);
    DecodeNativePackedBytes(scratch,gSaveWindowPackedC);
    CopyNativeHalfwords(scratch,gSaveWindowVramF,0x880);
    DecodeNativePackedBytes(scratch,gSaveWindowPackedD);
    CopyNativeHalfwords(scratch,gSaveWindowVramG,0x440);
    CopySaveRestoreSelectedResourcePair();
}
