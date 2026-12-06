#include "ffta/unsigned_types.h"
extern u8 *gNativePanelResources;
extern u8 gNativeMenuGraphics[];
extern u8 gNativeMenuDisplay[];
extern u8 *ConfigureNativeMenuWindow(u32,u32,void*,void*,void*,void*,void*,void*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void SnapshotNativeWindowRectangle(u32);
extern void DrawNativeTextFrame(u16*,u32,u32,u32,u32,u32,u32,u32);
extern u16 *NativeLayerCell(u32,u32,u32,u32);
/* Raw R2 interface: selected 8B7C0 immediately truncates R2 to LOW16,
 * before any observable use; this caller preserves its full working word. */
extern void WriteNativeTilePairs(u32,u16*,u32,u16,u16);
extern void WriteNativeTileSequence(u32,u16*,u16,u16,u16);

void InitializeNativeMenuPanelWindow(void) __asm__("CoreGlobal36_0008C16C");
void InitializeNativeMenuPanelWindow(void)
{
    u8 *context = gNativePanelResources;
    void *resource = *(void **)(context+12);
    void *header = *(void **)(context+20);
    u8 *graphics = gNativeMenuGraphics;
    u8 *planes;
    u8 *display;
    u16 *first_tile_destination;
    /* Original tile is defined in R8 before its readback for the H470 store. */
    register u32 first_tile asm("r8");
    register u32 display_zero asm("r0");
    u16 *destination;
    u16 *output;
    u32 columns;
    u32 rows;
    u32 frame_lines;
    /* Actual graphics root is defined before its +24 pointer load. */
    asm("" : "+r"(graphics));
    planes = *(u8 **)(graphics+24);
    ConfigureNativeMenuWindow(6,12,resource,header,
        planes,planes+468,planes+936,planes+1404,
        17,1,13,18,17,1,13,18,13,18);
    SnapshotNativeWindowRectangle(6);
    display = gNativeMenuDisplay;
    display[508] = 31;
    display[509] = 1;
    first_tile_destination = (u16 *)(display+470);
    /* The original address precedes the retained first tile definition. */
    asm("" : "+r"(first_tile_destination));
    /* Actual zero is live across the tile definition and H470 publication. */
    display_zero=0;
    asm("" : "+r"(display_zero));
    first_tile = 0x30d;
    asm("" : "+r"(first_tile));
    *first_tile_destination = first_tile;
    display[457] = (u8)display_zero;
    display[528] = 1;
    display[529] = 1;
    {
        u8 *frame_line_destination=display+530;
        /* The native byte destination is defined before the full 11 value. */
        asm("" : "+r"(frame_line_destination));
        frame_lines = 11;
        /* This same real word feeds the byte write and later outgoing word. */
        asm("" : "+r"(frame_lines));
        *frame_line_destination = (u8)frame_lines;
    }
    display[531] = 8;
    output = *(u16 **)(display+480);
    columns = display[496];
    rows = display[497];
    DrawNativeTextFrame(output,columns,rows,0x800,columns,13,3,frame_lines);
    destination = NativeLayerCell(6,1,1,1);
    WriteNativeTilePairs(6,destination,first_tile,11,0xb000);
    destination = NativeLayerCell(6,1,1,5);
    WriteNativeTilePairs(6,destination,0x323,11,0xb000);
    destination = NativeLayerCell(6,1,1,9);
    WriteNativeTilePairs(6,destination,0x339,11,0xb000);
    destination = NativeLayerCell(6,1,1,13);
    WriteNativeTilePairs(6,destination,0x34f,11,0xb000);
    destination = NativeLayerCell(6,1,1,7);
    WriteNativeTileSequence(6,destination,0x365,4,0xc000);
    destination = NativeLayerCell(6,1,1,11);
    WriteNativeTileSequence(6,destination,0x36d,4,0xc000);
    destination = NativeLayerCell(6,1,1,15);
    WriteNativeTileSequence(6,destination,0x375,4,0xc000);
    destination = NativeLayerCell(6,1,7,3);
    WriteNativeTilePairs(6,destination,0x37d,5,0xe000);
}
