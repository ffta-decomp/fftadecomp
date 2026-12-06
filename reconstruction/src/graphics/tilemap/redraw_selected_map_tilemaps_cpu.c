#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/0801B630/0801B630.c; original notices retained, no additional license grant. */

// 0x0801B630..0x0801B6C8: 152 bytes, 140 bytes of Thumb code and four
// literal words (data_0836DA74, data_0836DA7C, data_0836DA84, g_state_02007F40).
// Builds a 0x30-byte descriptor on the stack and hands it to func_0801AF08
// together with the two tile-map layer buffers.

typedef struct {
    u8 flags_a;
    u8 flags_b;
    u8 unknown_02[2];
    u8 screen_layout_kind;
    u8 unknown_05;
    u16 screen_block_byte_count;
    u16 map_width;
    u16 map_height;
    u8 unknown_0C[0x12];
    u16 fill_tile;
    u8 unknown_20[8];
    u16 scroll_pixel_x;
    u16 scroll_pixel_y;
    u8 unknown_2C[4];
} MapTilemapRedrawDescriptorView;

typedef struct {
    u8 unknown_00[0x1e];
    u16 fill_tile;
} MapFillTileStateView;

extern MapFillTileStateView g_state_02007F40;
extern u16 MapScreenBlockByteCounts[] __asm__("data_0836DA74");
extern u16 MapPixelWidths[] __asm__("data_0836DA7C");
extern u16 MapPixelHeights[] __asm__("data_0836DA84");

extern u16 *SelectMapTilemapBuffer(u8 layer) __asm__("func_0801AD1C");
extern void RedrawScrolledMapTilemaps(MapTilemapRedrawDescriptorView *descriptor, u32 first_screen_block_address, u32 second_screen_block_address, u16 *first_tilemap, u16 *second_tilemap, u32 use_dma) __asm__("func_0801AF08");

void RedrawSelectedMapTilemapsCpu(u16 scroll_tile_x, u16 scroll_tile_y, u8 screen_layout_kind, u32 first_screen_block_address, u32 second_screen_block_address) __asm__("func_0801B630");

void RedrawSelectedMapTilemapsCpu(u16 scroll_tile_x, u16 scroll_tile_y, u8 screen_layout_kind, u32 first_screen_block_address, u32 second_screen_block_address)
{
    MapTilemapRedrawDescriptorView descriptor;
    u16 *first_tilemap;

    descriptor.screen_layout_kind = screen_layout_kind;
    descriptor.screen_block_byte_count = MapScreenBlockByteCounts[screen_layout_kind];
    descriptor.map_width = MapPixelWidths[screen_layout_kind];
    descriptor.map_height = MapPixelHeights[screen_layout_kind];
    descriptor.flags_a = 0;
    descriptor.flags_b = 0;
    if (first_screen_block_address == 0)
        descriptor.flags_a = 0x80;
    if (second_screen_block_address == 0)
        descriptor.flags_b = 0x80;
    descriptor.scroll_pixel_x = scroll_tile_x << 3;
    descriptor.scroll_pixel_y = scroll_tile_y << 3;
    descriptor.fill_tile = g_state_02007F40.fill_tile;
    first_tilemap = SelectMapTilemapBuffer(0);
    RedrawScrolledMapTilemaps(&descriptor, first_screen_block_address, second_screen_block_address, first_tilemap, SelectMapTilemapBuffer(1), 0);
}
