#include "ffta/types.h" /* Upstream shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c; src/0801E954.c; original notices retained, no additional license grant. */

// 0x0801E954..0x0801EC28: 724 target bytes, including literal pool.

typedef struct {
    s16 x;
    s16 height;
    s16 z;
    s16 unknown_06;
} MapCellNeighborView;

struct PackedSpriteAttributePairView {
    u32 oam_attribute_pair;
    u16 unknown_04;
} __attribute__((packed));

/* One entry per OBJ shape (square, horizontal, vertical) and size (0-3):
 * data_08149964 holds the GBA OBJ dimensions in pixels (8x8 ... 64x64,
 * 16x8 ... 64x32, 8x16 ... 32x64), data_08149934 their log2 in tiles. */
typedef struct {
    u8 x;
    u8 z;
    u8 unknown_02;
    u8 unknown_03;
} SpriteExtentTableEntry;

extern u8 MapCellQueryControlByte __asm__("data_0200F1D0");
extern MapCellNeighborView NegativeMapCellNeighbors[3] __asm__("data_0200F1A0");
extern MapCellNeighborView PositiveMapCellNeighbors[3] __asm__("data_0200F1B8");
extern const SpriteExtentTableEntry SpriteExtentTileLog2[3][4] __asm__("data_08149934");
extern const SpriteExtentTableEntry SpriteExtentPixels[3][4] __asm__("data_08149964");
extern void (*MapCellScratchClearCallbacks[])(void *destination, u32 size)
    __asm__("g_callbacks_0836D4B8");
extern void ProjectBattlePoint(s16 world_x, s16 world_height, s16 world_z, s16 *first_output,
                          s16 *second_output, s16 *third_output) __asm__("func_0801C918");
extern u8 IsMapCellPresentInCurrentBounds(u8 column, u8 row) __asm__("func_0801CC7C");
extern u8 ReadMapCellFirstByte(u8 column, u8 row) __asm__("func_0801CC18");
extern u8 QueryProjectedMapCellState(s16 x, s16 z, s16 height, u8 minimum, u8 width, u8 depth) __asm__("func_0801E710");

u8 QueryProjectedSpriteCellState(s16 world_x, s16 world_height, s16 world_z, s16 screen_x_offset, s16 screen_y_offset,
                 const void *data, u8 flip_horizontal, u8 flip_vertical) __asm__("func_0801E954");

u8 QueryProjectedSpriteCellState(s16 world_x, s16 world_height, s16 world_z, s16 screen_x_offset, s16 screen_y_offset,
                 const void *data, u8 flip_horizontal, u8 flip_vertical)
{
    const struct PackedSpriteAttributePairView *entry = data;
    s16 projected_x, projected_y, projected_depth;
    u8 width, depth;
    u8 pixel_width, pixel_height;
    u32 oam_attribute_pair, shape, size;
    s16 offset;
    s16 x, z;

    ProjectBattlePoint(world_x, world_height, world_z, &projected_x, &projected_y, &projected_depth);
    /* layout is an OAM attribute pair, attr0 | attr1 << 16: the shape is
     * attr0 bits 14-15, the size attr1 bits 14-15, and the offsets are the
     * signed 9-bit X of attr1 and the signed 8-bit Y of attr0. */
    oam_attribute_pair = entry->oam_attribute_pair;
    size = oam_attribute_pair >> 30;
    shape = (oam_attribute_pair & 0xC000) >> 14;
    width = SpriteExtentTileLog2[shape][size].x;
    depth = SpriteExtentTileLog2[shape][size].z;
    pixel_width = SpriteExtentPixels[shape][size].x;
    pixel_height = SpriteExtentPixels[shape][size].z;
    offset = (oam_attribute_pair >> 16) & 0x1FF;
    if (offset & 0x100)
        offset |= 0xFF00;
    if (flip_horizontal)
        x = projected_x - offset - pixel_width;
    else
        x = offset + projected_x;
    /* Read again: the ROM reloads the four bytes (0x0801EA28); reusing
     * layout compiles 12 bytes shorter. */
    offset = entry->oam_attribute_pair & 0xFF;
    if (offset & 0x80)
        offset |= 0xFF80;
    if (flip_vertical)
        z = projected_y - offset - pixel_height;
    else
        z = offset + projected_y;
    x += screen_x_offset;
    z += screen_y_offset;

    {
        int column, row;

        MapCellScratchClearCallbacks[0](NegativeMapCellNeighbors, sizeof(NegativeMapCellNeighbors));
        column = world_x >> 5;
        row = world_z >> 5;

        if (column - 1 >= 0 && IsMapCellPresentInCurrentBounds(column - 1, row)) {
            NegativeMapCellNeighbors[0].x = column - 1;
            NegativeMapCellNeighbors[0].z = row;
            NegativeMapCellNeighbors[0].height = ReadMapCellFirstByte(NegativeMapCellNeighbors[0].x, NegativeMapCellNeighbors[0].z);
        }
        if (row - 1 >= 0 && IsMapCellPresentInCurrentBounds(column, row - 1)) {
            NegativeMapCellNeighbors[1].x = column;
            NegativeMapCellNeighbors[1].z = row - 1;
            NegativeMapCellNeighbors[1].height = ReadMapCellFirstByte(NegativeMapCellNeighbors[1].x, NegativeMapCellNeighbors[1].z);
        }
        NegativeMapCellNeighbors[2].x = column;
        NegativeMapCellNeighbors[2].z = row;
        NegativeMapCellNeighbors[2].height = ReadMapCellFirstByte(NegativeMapCellNeighbors[2].x, NegativeMapCellNeighbors[2].z);
    }
    MapCellQueryControlByte = 0;

    {
        int column, row;
        u8 has_x, has_z;

        MapCellScratchClearCallbacks[0](PositiveMapCellNeighbors, sizeof(PositiveMapCellNeighbors));
        column = world_x >> 5;
        row = world_z >> 5;

        has_x = 0;
        if (column + 1 <= 15 && IsMapCellPresentInCurrentBounds(column + 1, row)) {
            PositiveMapCellNeighbors[0].x = column + 1;
            PositiveMapCellNeighbors[0].z = row;
            PositiveMapCellNeighbors[0].height = ReadMapCellFirstByte(PositiveMapCellNeighbors[0].x, PositiveMapCellNeighbors[0].z);
            has_x = 1;
        }
        has_z = 0;
        if (row + 1 <= 15 && IsMapCellPresentInCurrentBounds(column, row + 1)) {
            PositiveMapCellNeighbors[1].x = column;
            PositiveMapCellNeighbors[1].z = row + 1;
            PositiveMapCellNeighbors[1].height = ReadMapCellFirstByte(PositiveMapCellNeighbors[1].x, PositiveMapCellNeighbors[1].z);
            has_z = 1;
        }
        if (has_x && has_z) {
            PositiveMapCellNeighbors[2].x = column + 1;
            PositiveMapCellNeighbors[2].z = row + 1;
            /* BUG: the diagonal cell's height is looked up at entry 1's
             * cell (column, row + 1): ldrb r0, [r4, #8]; ldrb r1, [r4, #0xc]
             * at 0x0801EBCC, where entry 2 sits at +0x10/+0x14.  So
             * func_0801E710's test of the high-side heights checks the cell
             * at (column, row + 1) twice and never the diagonal cell
             * (column + 1, row + 1).  No observable effect: that test (bgt
             * at 0x0801E8CE) and the fall-through after the low-side loop
             * both reach result + 1 at 0x0801E902, and the low-side exit
             * between them (bgt at 0x0801E8F8) is never taken for the
             * entries this function stores.  See docs/bugs/0801E954. */
#ifdef BUGFIX
            PositiveMapCellNeighbors[2].height = ReadMapCellFirstByte(PositiveMapCellNeighbors[2].x, PositiveMapCellNeighbors[2].z);
#else
            PositiveMapCellNeighbors[2].height = ReadMapCellFirstByte(PositiveMapCellNeighbors[1].x, PositiveMapCellNeighbors[1].z);
#endif
        }
    }

    return QueryProjectedMapCellState(x, z, projected_depth, world_height >> 4, width, depth);
}
