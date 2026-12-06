#include "ffta/unsigned_types.h"
typedef int s32;
extern u8 gNativeCaptionScratch[];
extern u8 *gNativeDetailContext;
extern u8 gNativeMenuGraphics[];
extern u8 gNativeMenuDisplay[];
extern u8 *ConfigureNativeMenuWindow(u32,u32,void*,void*,void*,void*,void*,void*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void RenderNativeTextLayout(u16*,u32,u32,u32,u32,u32,u32);
extern void FillNativeTextRows(u16*,u32,u32,u32,u32,u32,u32);
extern u16 *NativeLayerCell(u32,u32,u32,u32);
extern u32 LoadNativeWindowDescriptorTiles(void*,u16,u32);
extern void WriteSequentialNativeTiles(u32,u16*,u32,u32);
extern void WriteNativeTilePairs(u32,u16*,u16,u16,u16);
extern void CopyNativeHalfwords(const void*,void*,u32);

void InitializeNativeListCaptionWindow(void) __asm__("CoreRegion_00045668");
void InitializeNativeListCaptionWindow(void)
{
    u8 *scratch=gNativeCaptionScratch;
    register u8 *context asm("r0");
    void *resource;
    void *header;
    u8 *graphics;
    u8 *plane;
    u8 *display;
    u32 initial_tile;
    u16 *cells;
    u32 tile_count;
    s32 row;
    s32 next_row;
    u16 zero;
    register u16 *zero_target asm("r1");
    /* The scratch object is defined before the window and survives its calls. */
    asm("" : "+r"(scratch));
    context=gNativeDetailContext;
    resource=*(void **)(context+148);
    /* Locally initialized R0 root dies at W144 before the first call. */
    asm("" : "+r"(context));
    header=*(void **)(context+144);
    graphics=gNativeMenuGraphics;
    asm("" : "+r"(graphics));
    plane=*(u8 **)(graphics+20);
    ConfigureNativeMenuWindow(5,12,resource,header,plane,plane+616,0,0,
        1,9,28,11,1,9,28,11,28,11);
    display=gNativeMenuDisplay;
    RenderNativeTextLayout(*(u16 **)(display+408),display[420],display[421],
        192,display[420],5,12);
    FillNativeTextRows(*(u16 **)(display+404),28,11,192,28,1,12);
    initial_tile=0xc03e;
    /* Actual tile definition precedes both cell lookup and descriptor loading. */
    asm("" : "+r"(initial_tile));
    cells=NativeLayerCell(5,1,1,1);
    tile_count=LoadNativeWindowDescriptorTiles(scratch,62,17);
    WriteSequentialNativeTiles(initial_tile,cells,tile_count,1);
    {
        register u16 *caption_tile_destination asm("r1")=(u16 *)(display+394);
        register u32 caption_tile_word asm("r0");
        asm("" : "+r"(caption_tile_destination));
        caption_tile_word=383;
        asm("" : "+r"(caption_tile_word) : "r"(caption_tile_destination));
        *caption_tile_destination=(u16)caption_tile_word;
    }
    display[424]=26;
    display[425]=8;
    row=0;
    do {
        u16 *loop_cells;
        next_row=row+2;
        /* This returned cell dies at the next call, unlike the earlier
         * cell that survives LoadNativeWindowDescriptorTiles. */
        loop_cells=NativeLayerCell(5,1,1,next_row);
        WriteNativeTilePairs(5,loop_cells,(u16)(row*26+383),26,0xc000);
        row=next_row;
    } while(row<=7);
    zero_target=&zero;
    /* Preserve address-before-zero and the independently formed CpuSet source. */
    asm("" : "+r"(zero_target));
    *zero_target=0;
    CopyNativeHalfwords(&zero,(void *)0x0600afe0,0x01000d00);
}
