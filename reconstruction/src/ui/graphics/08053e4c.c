/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08053E4C.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08053E4C.c
 * Git blob fdc866d97575369a272bf89a1018fa42a0c51b36.
 * Body unchanged; original export-name-only adaptation.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

typedef struct {
    u8 unknown_00[0x15];
    u8 width;
    u8 unknown_16[6];
    u16 tile;
} TileRun;

typedef struct {
    u8 unknown_00[0x10];
    u8 *tiles;
} GraphicsState;

extern GraphicsState data_030008B0;
extern const u8 *const g_table_08526680[];

extern void func_080CB980(void *buffer, u32 graphic);
extern u8 func_080543CC(TileRun *run, u8 row);
extern void func_08013A88(void *tiles, u16 count);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern u16 func_08015110(void *text, void *tiles, const u8 *name, u8 style, u8 mode);

void CoreClosure31_00053E4C(TileRun *run, void *text, u16 entry, u8 row, u8 style)
{
    u32 icon[32];
    u16 offset;
    u8 *tiles;
    u16 name;

    if (entry > 85)
        func_080CB980(icon, 394);
    else
        func_080CB980(icon, 393);
    offset = func_080543CC(run, row);
    offset %= 5u;
    offset *= (u16)(run->width * 2);
    tiles = data_030008B0.tiles + (run->tile + offset) * 32;
    func_08013A88(tiles + 128, (run->width - 2) * 2);
    func_0814186C(icon, tiles, 64);
    name = entry > 85 ? entry - 85 : entry;
    func_08015110(text, tiles + 128, g_table_08526680[name + 625], style, 1);
}
