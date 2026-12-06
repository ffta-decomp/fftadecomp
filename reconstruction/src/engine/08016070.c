#include "text/command_icon.h"
#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08016070.c; SHA256 b5b3e4364b3b6621efc25fd4daac0bc743a2ec498c18a539ee047f7fd38f3aea; original notices retained. */

/* Complete [0x08016070, 0x080161A0), 304 bytes: 145 instructions and the
 * literal words for gTextIconTileSurfaceView (0x080160F8) and gTextCommandIconTileBuffer
 * (0x0801619C).  Draws the icon of an "@g" text command: it finds the text
 * cursor's character cell from its tile address, places a 2x2 block of tile
 * numbers in the window's tilemap and copies the icon's four tiles to the
 * cursor, then advances the cursor by 16 pixels, including when missing.  Called from func_080120F0
 * (0x080127F8) and func_080154D8 (0x08015792). */

extern TextIconSurfaceView gTextIconTileSurfaceView __asm__("data_030008B0");
extern u8 gTextCommandIconTileBuffer[] __asm__("data_02003CB0");
extern u8 DecodeTextCommandIconTiles(void *destination, u8 code, u8 *missing) __asm__("func_08015DAC");
extern void CopyTextIconHalfwordsBiosView(const void *source, void *destination, u32 control) __asm__("func_0814186C");
extern void AdvanceTextIconCursor(TextIconCursorView *cursor, s16 amount) __asm__("func_08013728");

/* SWI CpuSet control 0x40 copies 64 halfwords, four 4bpp 8x8 tiles.
 * Keep the original pointer-argument BIOS view and signed cursor delta. */
enum {
    TEXT_ICON_HALFWORD_COUNT = 0x40,
    TEXT_ICON_CURSOR_ADVANCE_PIXELS = 16
};


void RenderTextCommandIcon(u8 code, TextIconCursorView *cursor, void *graphics, u8 width,
                   u8 x, u8 y, u16 base, u16 flags)
{
    u8 missing = 0;
    /* The ROM copies the incoming pointer from r2 to sb at 0x080160AA,
     * between the missing-flag store and row = 0. */
    TextIconSurfaceView *display = graphics;
    u8 row = 0;
    u32 cells;
    u8 column;
    u8 top;
    u8 left;
    u16 tile;
    u16 *map;
    u8 palette_index;

    /* The difference and the shift are two operations on one register:
     * subs r1, r1, r0 at 0x080160BA, then lsrs r1, r1, #6. */
    cells = cursor->destination - (gTextIconTileSurfaceView.tiles + base * 32);
    cells >>= 6;
    while (cells >= width) {
        cells -= width;
        row += 2;
    }
    column = cells;

    top = (flags & 0xC0) ? 2 : 1;
    if (flags & 0x20)
        left = (flags & 0x10) ? 3 : 8;
    else
        left = 1;
    if (code >= 0x81 && code <= 0x85)
        top++;

    tile = base + row * width + column * 2;
    map = &display->tilemap[(y + top + row) * 32 + (x + left + column)];
    palette_index = DecodeTextCommandIconTiles(gTextCommandIconTileBuffer, code, &missing);
    if (!missing) {
        tile += palette_index << 12;
        map[0] = tile++;
        map[1] = tile++;
        map[32] = tile++;
        map[33] = tile;
        CopyTextIconHalfwordsBiosView(gTextCommandIconTileBuffer, cursor->destination, TEXT_ICON_HALFWORD_COUNT);
    }
    AdvanceTextIconCursor(cursor, TEXT_ICON_CURSOR_ADVANCE_PIXELS);
}
