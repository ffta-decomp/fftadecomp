#include "ffta/types.h"

/* Source rows contain 64 tiles; one hardware screen-block row contains 32. */
enum {
    MAP_TILEMAP_SOURCE_ROW_BYTES = 128,
    MAP_TILEMAP_SCREEN_ROW_BYTES = 64,
    MAP_TILEMAP_WIDE_SCREEN_COLUMNS = 64,
    MAP_TILEMAP_SCREEN_BLOCK_COLUMNS = 32,
    MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN = 31,
    MAP_TILEMAP_SECOND_SCREEN_BLOCK_BYTES = 0x800,
    MAP_TILEMAP_DMA_ENABLE = 0x80000000u,
};

typedef struct MapTilemapCopyRequest {
    u8 map_bank;
    u8 tile_width;
    u8 tile_height;
    u8 source_tile_x;
    u8 source_tile_y;
} MapTilemapCopyRequest;

enum RegionField { SOURCE_X, SOURCE_Y, DESTINATION_X, DESTINATION_Y, REGION_WIDTH, REGION_HEIGHT };

typedef struct MapTilemapDmaRegisterView {
    const void *source;
    void *destination;
    u32 control;
} MapTilemapDmaRegisterView;

extern void ReadMapScrollPixels(s16 *x, s16 *y) __asm__("RetailCall_0801e700");
extern unsigned int ReadMapScreenWidthPixels(void) __asm__("RetailCall_0801e674");
extern u16 ReadMapScreenHeightPixels(void) __asm__("RetailCall_0801e680");
extern u16 *SelectMapTilemapBuffer(u8 map_bank) __asm__("RetailCall_0801ad1c");
extern u16 *SelectMapScreenBlockAddress(u8 map_bank) __asm__("RetailCall_0801e6b4");

void CopyVisibleMapTilemapRectangleDma0(const MapTilemapCopyRequest *request) __asm__("TaskConstructor45_000207F4");

void CopyVisibleMapTilemapRectangleDma0(const MapTilemapCopyRequest *request)
{
    /* Original two raw records share one SP root, stride eight. */
    u8 regions[2][8];
    u8 enabled_regions_storage[2];
    register u8 *enabled asm("r8");
    u8 *active_region_flags;
    s16 scroll_x;
    s16 scroll_y;
    /* Original spill order: right word at SP24, width word at SP28. */
    u16 right;
    u16 screen_width;
    u16 screen_height;
    u16 left;
    u16 top;
    u16 bottom;
    u32 right_working;
    u32 bottom_working;
    int signed_left;
    u16 *source;
    u16 *destination;

    regions[0][SOURCE_X] = request->source_tile_x;
    regions[0][SOURCE_Y] = request->source_tile_y;
    regions[0][REGION_WIDTH] = request->tile_width;
    regions[0][REGION_HEIGHT] = request->tile_height;
    {
        register u8 *initialFlags asm("r3") = enabled_regions_storage;
        asm("" : "+r" (initialFlags));
        enabled = initialFlags;
        initialFlags[0] = 0;
        initialFlags[1] = 0;
    }
    ReadMapScrollPixels(&scroll_x, &scroll_y);
    screen_width = ReadMapScreenWidthPixels();
    screen_height = ReadMapScreenHeightPixels();
    scroll_x >>= 3;
    scroll_y >>= 3;
    screen_width >>= 3;
    screen_height >>= 3;
    left = request->source_tile_x - scroll_x;
    right_working = request->tile_width;
    right_working += left;
    right_working -= 1;
    right = right_working;
    top = request->source_tile_y - scroll_y;
    bottom_working = request->tile_height;
    bottom_working += top;
    bottom_working -= 1;
    bottom = bottom_working;
    regions[0][DESTINATION_X] = left;
    regions[0][DESTINATION_Y] = top;
    signed_left = (s16)left;
    {
        register u8 *relayFlags asm("r9") = enabled;
        asm("" : "+r" (relayFlags));
        active_region_flags = relayFlags;
    }
    if (signed_left < 0) {
        regions[0][DESTINATION_X] = 0;
        regions[0][REGION_WIDTH] += left;
        regions[0][SOURCE_X] -= left;
    }
    if ((s16)right >= screen_width)
        regions[0][REGION_WIDTH] = screen_width - regions[0][SOURCE_X];
    if ((s16)top < 0) {
        regions[0][DESTINATION_Y] = 0;
        regions[0][REGION_HEIGHT] += top;
        regions[0][SOURCE_Y] -= top;
    }
    if ((s16)bottom >= screen_height)
        regions[0][REGION_HEIGHT] = screen_height - regions[0][SOURCE_Y];

    if (screen_width == MAP_TILEMAP_WIDE_SCREEN_COLUMNS) {
        regions[1][SOURCE_X] = regions[0][SOURCE_X];
        regions[1][SOURCE_Y] = regions[0][SOURCE_Y];
        regions[1][DESTINATION_X] = regions[0][DESTINATION_X];
        if (regions[1][DESTINATION_X] > MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN)
            regions[1][DESTINATION_X] -= MAP_TILEMAP_SCREEN_BLOCK_COLUMNS;
        regions[1][DESTINATION_Y] = regions[0][DESTINATION_Y];
        regions[1][REGION_WIDTH] = regions[0][REGION_WIDTH];
        regions[1][REGION_HEIGHT] = regions[0][REGION_HEIGHT];
        if (signed_left > MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN)
            goto enableSecondary;
        if ((s16)right <= MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN)
            goto enablePrimary;
        regions[1][REGION_WIDTH] = right - MAP_TILEMAP_SCREEN_BLOCK_LAST_COLUMN;
        regions[0][REGION_WIDTH] -= regions[1][REGION_WIDTH];
        regions[1][SOURCE_X] = regions[0][SOURCE_X] + regions[0][REGION_WIDTH];
        regions[1][DESTINATION_X] = regions[0][DESTINATION_X] + regions[0][REGION_WIDTH];
        active_region_flags[0] = 1;
        active_region_flags[1] = 1;
        goto regionsReady;
enableSecondary:
        {
            register u32 enabledValue asm("r0") = 1;
            register u8 *flagAddress asm("r3") = active_region_flags;
            /* Original independent secondary-only store value/address phase. */
            asm("" : "+r" (enabledValue), "+r" (flagAddress));
            flagAddress[1] = enabledValue;
        }
        goto regionsReady;
enablePrimary:
        active_region_flags[0] = 1;
        goto regionsReady;
    }
    active_region_flags[0] = 1;
regionsReady:
    /* Retain the real initialized flags base through its clipping phase. */
    asm volatile ("" : : "r" (enabled));
    source = SelectMapTilemapBuffer(request->map_bank);
    destination = SelectMapScreenBlockAddress(request->map_bank);
    if (active_region_flags[0]) {
        u32 source_row_address = regions[0][SOURCE_Y];
        register u32 source_column_bytes asm("r4");
        u32 destination_row_address;
        u32 destination_column_bytes;
        u16 tile_width;
        u16 tile_height;
        u16 row;
        source_row_address <<= 7;
        source_row_address += (u32)source;
        source_column_bytes = regions[0][SOURCE_X] * 2;
        /* Original source-column R4 dies at the first final source ADD. */
        asm("" : "+r" (source_column_bytes));
        destination_row_address = regions[0][DESTINATION_Y];
        destination_row_address <<= 6;
        destination_row_address += (u32)destination;
        destination_column_bytes = regions[0][DESTINATION_X] * 2;
        tile_width = regions[0][REGION_WIDTH];
        source_row_address += source_column_bytes;
        destination_row_address += destination_column_bytes;
        tile_height = regions[0][REGION_HEIGHT];
        for (row = 0; row < tile_height; row++) {
            volatile MapTilemapDmaRegisterView *dma = (volatile MapTilemapDmaRegisterView *)0x040000b0;
            dma->source = (const void *)source_row_address;
            dma->destination = (void *)destination_row_address;
            dma->control = MAP_TILEMAP_DMA_ENABLE | tile_width;
            (void)dma->control;
            while (dma->control & MAP_TILEMAP_DMA_ENABLE) {
            }
            source_row_address += MAP_TILEMAP_SOURCE_ROW_BYTES;
            destination_row_address += MAP_TILEMAP_SCREEN_ROW_BYTES;
        }
    }
    if (active_region_flags[1]) {
        u32 source_row_address = regions[1][SOURCE_Y];
        register u32 source_column_bytes asm("r3");
        register u32 screen_block_offset asm("r3");
        u32 destination_row_address;
        u32 destination_column_bytes;
        register u32 tile_width asm("r6");
        u16 tile_height;
        u16 row;
        source_row_address <<= 7;
        source_row_address += (u32)source;
        source_column_bytes = regions[1][SOURCE_X] * 2;
        /* Independent second-site column R3 dies before the0x800 page offset. */
        asm("" : "+r" (source_column_bytes));
        destination_row_address = regions[1][DESTINATION_Y];
        destination_row_address <<= 6;
        destination_row_address += (u32)destination;
        destination_row_address += regions[1][DESTINATION_X] * 2;
        tile_width = regions[1][REGION_WIDTH];
        /* Defined byte value is consumed as a full control-word operand in R6. */
        asm("" : "+r" (tile_width));
        source_row_address += source_column_bytes;
        screen_block_offset = MAP_TILEMAP_SECOND_SCREEN_BLOCK_BYTES;
        /* Source column has died; original R3 now carries this actual page offset. */
        asm("" : "+r" (screen_block_offset));
        destination_row_address += screen_block_offset;
        tile_height = regions[1][REGION_HEIGHT];
        row = 0;
        if (row < tile_height) {
            register volatile MapTilemapDmaRegisterView *dma asm("r5") = (volatile MapTilemapDmaRegisterView *)0x040000b0;
            register u32 control asm("r3");
            register u32 busy_mask asm("r8");
            /* Original one DMA0 base definition, live through the whole row loop. */
            asm("" : "+r" (dma));
            /* Original preserved outer mask feeds control and each busy snapshot. */
            busy_mask = MAP_TILEMAP_DMA_ENABLE;
            asm("" : "+r" (busy_mask));
            control = busy_mask;
            /* Real low working mask precedes consuming the distinct byte-width. */
            asm("" : "+l" (control));
            control |= tile_width;
            do {
                u32 busy;
                register u32 next_row asm("r6");
                register u32 normalized_row asm("r0");
                dma->source = (const void *)source_row_address;
                dma->destination = (void *)destination_row_address;
                dma->control = control;
                (void)dma->control;
                busy = dma->control & busy_mask;
                source_row_address += MAP_TILEMAP_SOURCE_ROW_BYTES;
                destination_row_address += MAP_TILEMAP_SCREEN_ROW_BYTES;
                next_row = (u32)row + 1;
                /* Original fullword next row survives polling before u16 assignment. */
                asm("" : "+r" (next_row));
                if (busy) {
                    register u32 poll_mask asm("r4") = MAP_TILEMAP_DMA_ENABLE;
                    /* Original busy-path mask definition, used by every poll. */
                    asm("" : "+r" (poll_mask));
                    while (dma->control & poll_mask) {
                    }
                }
                normalized_row = next_row << 16;
                /* Original final working normalization is separate from next-row carry. */
                asm("" : "+r" (normalized_row));
                row = normalized_row >> 16;
            } while (row < tile_height);
        }
    }
}
