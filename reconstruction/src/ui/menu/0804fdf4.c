/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/0804FDF4.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

typedef struct {
    u8 unknown_00[0x0C];
    u16 *row;
    u8 unknown_10[5];
    u8 width;
    u8 unknown_16[8];
    u8 stride;
} Menu0804FDF4;

typedef struct {
    u8 unknown_00[0x48];
    Menu0804FDF4 menu;
    u8 unknown_68[0x28];
    s8 *enabled;
} State0804FDF4;

extern const u16 g_table_08529EE4[];
extern u32 func_080CE4DC(u16 index, u8 selector);
extern u32 func_080CB9CC(u16 category);
extern u16 func_080161A0(u8 x, u8 y, u8 width);

/* Complete target [0x0804FDF4, 0x0804FF48): 340 bytes, 135 instructions.
 * 02bc0847
 */
u32 func_0804FDF4(State0804FDF4 *state, u16 x, u16 y, u16 selection)
{
    Menu0804FDF4 *menu = &state->menu;
    u16 id = g_table_08529EE4[selection - 1];
    u8 category = func_080CE4DC(id, 2);
    u8 palette;
    u16 tile;
    u16 *tiles;

    category += 15;
    if (func_080CE4DC(id, 1) == 1)
        category = 6;
    if (state->enabled[selection - 1] == 0)
        category = 19;
    palette = func_080CB9CC(category);
    /* An addition, as in the ROM: adds r0, #0xf9 at 0x0804FE6E (0xF9 is
     * -7 as a byte); every subtraction of 7 compiles to subs #7. */
    if (y != 0 && category == 19)
        palette += -7;

    /* The ROM lays the case blocks out as 16, 18, 17, 6, default
     * (0x0804FEC4, FEC8, FECE, FED4, FEDA); case 15 has no block. */
    tile = 0xE0;
    switch (category) {
    case 15:
        break;
    case 16:
        tile += 4;
        break;
    case 18:
        tile += 12;
        break;
    case 17:
        tile += 8;
        break;
    case 6:
        tile += 16;
        break;
    default:
        tile += 20;
        break;
    }

    tiles = menu->row + func_080161A0(x, y, menu->stride);
    tiles[0] = tile++ | (palette << 12);
    tiles[1] = tile++ | (palette << 12);
    tiles += menu->width;
    tiles[0] = tile++ | (palette << 12);
    /* Every tile is a post-increment, the last one dead, as in
     * src/0804FBB0.c: the ROM keeps the fourth tile in r0 (0x0804FF24-
     * 0x0804FF30), where the first two increments go back to r5. */
    tiles[1] = tile++ | (palette << 12);
    return category == 19;
}
