#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801AF08.c; SHA256 f45ad6e89378db52e4134a4237ca5cfa675031bdb02bfb8528575cc2b94cb089; original notices retained. */

/* func_0801AF08 - complete [0x0801AF08, 0x0801B5D4): 1740 bytes, 826 instructions.
 * Target:
 * f0b557464e464546e0b48bb0019002910392049314980006000e059000200790
 * 019a118d48420004030c0893002802dd0124079412e0074d281c019a12898018
 * 08180004030c0893002805dd0224079404e0000000feffff002508950198418d
 * 48420004040c002804dd042007990143079114e0084a101c019b5b89c0180818
 * 0004040c002809dd0820079d05432806000e079003e0000000feffff00240898
 * 00040a90079900295fd003f049fb000600282ad0059a002a1ad0019bd98bda88
 * 6846018009490860029d4d6052088120000602438a6088688868802212060028
 * 13da886810400028fbd10ee0b00000040198c18bc28868460180520880204004
 * 02436846029926f12dfc03f021fb000600282ad0059900291ad0019ad18bd288
 * 6846018009490860039b4b6052088120000602438a6088688868802212060028
 * 13da886810400028fbd10ee0b0000004019de98bea8868460180520880204004
 * 02436846039926f1fdfb0a990814019a1389984200dd9fe22104081452899042
 * 00dd99e20a9ce0140004000c0890c8140004040c2025aa46d20890460198018d
 * 0804c0140004020c019d688d0004c0140004000c069000250020099080204000
 * 834200d0c2e003200799084000280dd053460899581a0004000c82460120079b
 * 1840002802d000224804050c0c200799084000280bd04346181b0004000c8046
 * 04200140002902d00020069009940699880110180004000c8146099a90012818
 * 0004070c03f08cfa0006002840d0059b002b27d04c466000049d43190298c119
 * 0022424534d20e4c80252d06ac4656462e4323606160a660a068a06865462840
 * 80334031551c002805d080221206a06810400028fbd12804020c4245e9d317e0
 * b000000449464800049a8518029bdc190026059840450bd2281c211c524626f1
 * 61fb80354034701c0004060c4645f3d303f04efa0006002800d1f8e105990029
 * 2cd04a465000139bc218039ce1190023434500d3ebe1104c80252d06a9464f46
 * 5046074322606160a760a068a0684d462840161c803640315d1c002805d08023
 * 1b06a06818400028fbd1321c2804030c4345e7d3cbe10000b000000449464800
 * 139a8518039bdc1900260598404500d3bde1281c211c524626f114fb80354034
 * 701c0004060c4645f3d3b0e1202290460c20079b184000280ad0101b0004000c
 * 804604201840002802d0002006900994202292460804c0140004020c089b1804
 * 01140a901f2905dd0220079c2040002800d1b9e00120079b1840002809d00022
 * 5446089d601b0004000c82460a98050c0de00220079b1840002808d0202906dd
 * 081c20385446201a0004000c82460699880110180004000c8146099a90016900
 * 40180004070c03f0abf90006002843d0059b002b2ad04c46600004994518029a
 * d1190023434537d20f4a80242406a44656462643156051609660906890686446
 * 204080350c1c40340133002805d080210906906808400028fbd1211c1804030c
 * 4345e7d318e00000b00000044d46680004994518029ad4190026059b43450bd2
 * 281c211c524626f17dfa80354034701c0004060c4645f3d303f06af900060028
 * 42d0059c002c29d04d46680013994218039bd9190024444536d20f4b80273f06
 * 3e1c55462e431a6059609e60986898683840151c803540310134002805d08022
 * 1206986810400028fbd12a1c2004040c4445e8d318e00000b000000449464800
 * 139a8518039bdc190026059840450bd2281c211c524626f135fa80354034701c
 * 0004060c4645f3d320218a46019a108d0004c01420300004020c00250a9b1914
 * 1f2905dd0120079c2040002800d1bee00220079b1840002806d054460899601a
 * 0004000c824614e00120079b0340002b0fd0202909dd002220395446601a0004
 * 000c824609040d0c03e02020401a0004020c0699880110180004000c8146099a
 * 90016900401880231b01c0180004070c03f0d6f80006002840d0059c002c27d0
 * 4d46680004994318029ad1190022424534d20e4c80252d06ac4656462e432360
 * 6160a660a068a0686546284080334031551c002805d080221206a06810400028
 * fbd12804020c4245e9d317e0b000000449464800049a8518029bdc1900260598
 * 40450bd2281c211c524626f1abf980354034701c0004060c4645f3d303f098f8
 * 0006002843d0059900292bd04a465000139bc218039ce1190023434537d2104c
 * 80252d06a9464f465046074322606160a760a068a0684d462840151c80354031
 * 5e1c002805d080231b06a06818400028fbd12a1c3004030c4345e7d317e00000
 * b000000449464800139a8618039bdd19002444450bd2301c291c524626f162f9
 * 80364035601c0004040c4445f3d3019ca18d05480840a0850bb038bc9846a146
 * aa46f0bc01bc0047feff0000
 *
 * Redraws the two BG tile maps for the scroll position in the state.  When
 * the view runs past an edge of the map (bit 0 left, 1 right, 2 top,
 * 3 bottom), both screen blocks are first filled with the fill tile.  The
 * visible window of each 64-tile-wide map buffer is then copied to its
 * screen block a row at a time, by DMA0 or by BIOS CpuSet as use_dma says,
 * for each layer that func_0801E648 / func_0801E658 report enabled.  A map
 * 256 pixels wide is one copy; a wider one is two, the columns from 32 on
 * going to the second screen block, 0x800 bytes further on.  Bit 0 of the
 * state flags is cleared at the end.
 */

enum MapRedrawOutsideEdges {
    MAP_REDRAW_OUTSIDE_LEFT = 1,
    MAP_REDRAW_OUTSIDE_RIGHT = 2,
    MAP_REDRAW_OUTSIDE_TOP = 4,
    MAP_REDRAW_OUTSIDE_BOTTOM = 8,
};

typedef struct {
    u8 unknown_00[6];
    u16 screen_block_byte_count;
    u16 map_width;
    u16 map_height;
    u8 unknown_0C[0x12];
    u16 fill_tile;
    u8 unknown_20[8];
    s16 scroll_x;
    s16 scroll_y;
    u16 flags;
} MapTilemapRedrawStateView;

typedef struct {
    const void *source;
    void *destination;
    u32 control;
} MapDma0RegisterView;

extern MapDma0RegisterView MapDma0Registers __asm__("data_040000B0");
extern u8 func_0801E648(void);
extern u8 func_0801E658(void);
extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");

/* One DMA0 transfer and its completion wait, the register sequence of
 * src/080012BC.c's DMA0_COPY32; the ROM has it eight times (0x0801AFCC,
 * 0x0801B02C and the six row loops). */
#define DMA0_TRANSFER(source_address, dest, cnt)                                        \
    {                                                                        \
        /* plausible: DMA0 MMIO requires word writes and control readback. */ \
        volatile MapDma0RegisterView *dma = &MapDma0Registers;                 \
        dma->source = (source_address);                                                 \
        dma->destination = (dest);                                           \
        dma->control = (cnt);                                                \
        (void)dma->control;                                                  \
    }                                                                        \
    {                                                                        \
        /* plausible: each test reads the current DMA0 enable bit. */        \
        volatile MapDma0RegisterView *dma = &MapDma0Registers;                 \
        while (dma->control & 0x80000000)                                    \
            ;                                                                \
    }

/* Fills size bytes with one tile number.  The fill helpers are inline
 * functions: each call loads both arguments, the tile and the size, before
 * the tile is stored to the stack (0x0801AFC4-0x0801AFCA, 0x0801AFFA-0x0801B000
 * and the two calls for the second layer). */
static inline void dma_fill16(u16 value, void *destination, u16 size)
{
    u16 fill = value;

    DMA0_TRANSFER(&fill, destination, 0x81000000 | (size / 2));
}

static inline void cpu_fill16(u16 value, void *destination, u16 size)
{
    u16 fill = value;

    BiosCpuSet(&fill, destination, 0x01000000 | (size / 2));
}

/* Copies height rows of width tiles from a 64-tile-wide map buffer to a
 * 32-tile-wide screen block, the row loop of src/08020BA0.c's copy_rows.
 * The ROM has six copies of each loop. */
static inline void dma_copy_rows(const u16 *source, u8 *destination, u16 row_tile_count, u16 row_count)
{
    u16 i;

    for (i = 0; i < row_count; i++) {
        DMA0_TRANSFER(source, destination, 0x80000000 | row_tile_count);
        source += 64;
        destination += 64;
    }
}

static inline void cpu_copy_rows(const u16 *source, u8 *destination, u16 row_tile_count, u16 row_count)
{
    u16 i;

    for (i = 0; i < row_count; i++) {
        BiosCpuSet(source, destination, row_tile_count);
        source += 64;
        destination += 64;
    }
}

#define COPY_ROWS(source, destination)                      \
    {                                                       \
        if (use_dma)                                        \
            dma_copy_rows(source, destination, copy_columns, copy_rows); \
        else                                                \
            cpu_copy_rows(source, destination, copy_columns, copy_rows); \
    }

#define FILL(destination)                                                       \
    {                                                                           \
        if (use_dma)                                                            \
            dma_fill16(state->fill_tile, destination, state->screen_block_byte_count);     \
        else                                                                    \
            cpu_fill16(state->fill_tile, destination, state->screen_block_byte_count);     \
    }

void RedrawScrolledMapTilemaps(MapTilemapRedrawStateView *state, u8 *first_screen_blocks, u8 *second_screen_blocks, u16 *first_tilemap,
                   u16 *second_tilemap, u8 use_dma) __asm__("func_0801AF08");

void RedrawScrolledMapTilemaps(MapTilemapRedrawStateView *state, u8 *first_screen_blocks, u8 *second_screen_blocks, u16 *first_tilemap,
                   u16 *second_tilemap, u8 use_dma)
{
    u16 source_tile_x;
    u16 source_tile_y;
    u8 outside_edges = 0;
    s16 outside_x;
    s16 outside_y;
    u16 copy_columns;
    u16 copy_rows;
    u16 destination_tile_x;
    u16 destination_tile_y;
    u16 source_tile_offset;
    u16 destination_byte_offset;

    outside_x = -state->scroll_x;
    if (outside_x > 0)
        outside_edges |= MAP_REDRAW_OUTSIDE_LEFT;
    else {
        outside_x = state->scroll_x + (state->map_width - 0x200);
        if (outside_x > 0)
            outside_edges |= MAP_REDRAW_OUTSIDE_RIGHT;
        else
            outside_x = 0;
    }
    outside_y = -state->scroll_y;
    if (outside_y > 0)
        outside_edges |= MAP_REDRAW_OUTSIDE_TOP;
    else {
        outside_y = state->scroll_y + (state->map_height - 0x200);
        if (outside_y > 0)
            outside_edges |= MAP_REDRAW_OUTSIDE_BOTTOM;
        else
            outside_y = 0;
    }

    if (outside_edges) {
        if (func_0801E648())
            FILL(first_screen_blocks);
        if (func_0801E658())
            FILL(second_screen_blocks);
    }

    if (outside_x > state->map_width)
        return;
    if (outside_y > state->map_height)
        return;

    outside_x = outside_x >> 3;
    outside_y = outside_y >> 3;
    copy_columns = 32;
    copy_rows = state->map_height >> 3;
    source_tile_x = state->scroll_x >> 3;
    source_tile_y = state->scroll_y >> 3;
    destination_tile_x = 0;
    destination_tile_y = 0;

    if (state->map_width == 256) {
        if (outside_edges & (MAP_REDRAW_OUTSIDE_LEFT | MAP_REDRAW_OUTSIDE_RIGHT)) {
            copy_columns -= outside_x;
            if (outside_edges & MAP_REDRAW_OUTSIDE_LEFT) {
                source_tile_x = 0;
                destination_tile_x = outside_x * 2;
            }
        }
        if (outside_edges & (MAP_REDRAW_OUTSIDE_TOP | MAP_REDRAW_OUTSIDE_BOTTOM)) {
            copy_rows -= outside_y;
            if (outside_edges & MAP_REDRAW_OUTSIDE_TOP) {
                source_tile_y = 0;
                destination_tile_y = outside_y;
            }
        }
        source_tile_offset = source_tile_x + source_tile_y * 64;
        destination_byte_offset = destination_tile_x + destination_tile_y * 64;
        if (func_0801E648())
            COPY_ROWS(first_tilemap + source_tile_offset, first_screen_blocks + destination_byte_offset);
        if (func_0801E658())
            COPY_ROWS(second_tilemap + source_tile_offset, second_screen_blocks + destination_byte_offset);
    } else {
        copy_rows = 32;
        if (outside_edges & (MAP_REDRAW_OUTSIDE_TOP | MAP_REDRAW_OUTSIDE_BOTTOM)) {
            copy_rows -= outside_y;
            if (outside_edges & MAP_REDRAW_OUTSIDE_TOP) {
                source_tile_y = 0;
                destination_tile_y = outside_y;
            }
        }

        copy_columns = 32;
        source_tile_x = state->scroll_x >> 3;
        if (outside_x < 32 || (outside_edges & MAP_REDRAW_OUTSIDE_RIGHT)) {
            if (outside_edges & MAP_REDRAW_OUTSIDE_LEFT) {
                source_tile_x = 0;
                copy_columns -= outside_x;
                destination_tile_x = outside_x;
            } else if (outside_edges & MAP_REDRAW_OUTSIDE_RIGHT) {
                if (outside_x > 32)
                    copy_columns -= outside_x - 32;
            }
            source_tile_offset = source_tile_x + source_tile_y * 64;
            destination_byte_offset = destination_tile_y * 64 + destination_tile_x * 2;
            if (func_0801E648())
                COPY_ROWS(first_tilemap + source_tile_offset, first_screen_blocks + destination_byte_offset);
            if (func_0801E658())
                COPY_ROWS(second_tilemap + source_tile_offset, second_screen_blocks + destination_byte_offset);
        }

        copy_columns = 32;
        source_tile_x = (state->scroll_x >> 3) + 32;
        destination_tile_x = 0;
        if (outside_x < 32 || (outside_edges & MAP_REDRAW_OUTSIDE_LEFT)) {
            if (outside_edges & MAP_REDRAW_OUTSIDE_RIGHT) {
                copy_columns -= outside_x;
            } else if (outside_edges & MAP_REDRAW_OUTSIDE_LEFT) {
                if (outside_x > 32) {
                    source_tile_x = 0;
                    copy_columns -= outside_x - 32;
                    destination_tile_x = outside_x - 32;
                } else {
                    source_tile_x = 32 - outside_x;
                }
            }
            source_tile_offset = source_tile_x + source_tile_y * 64;
            destination_byte_offset = destination_tile_y * 64 + destination_tile_x * 2 + 0x800;
            if (func_0801E648())
                COPY_ROWS(first_tilemap + source_tile_offset, first_screen_blocks + destination_byte_offset);
            if (func_0801E658())
                COPY_ROWS(second_tilemap + source_tile_offset, second_screen_blocks + destination_byte_offset);
        }
    }
    state->flags &= ~1;
}
