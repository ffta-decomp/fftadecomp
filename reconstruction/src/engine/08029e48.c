#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08029E48.c; SHA256 439e3e8047ba3707c9668b0acc9a602fb92a0e138e4b4fa5b8749e8239d9cf6e; original notices retained. */

/* Complete target [0x08029E48, 0x08029F18): 208 bytes, 89 instructions.
 * f0b54f464646c0b481b0141c0899099a120681460f04f8121b041914401840004d46
 * 69690d18002a10d16e460224002737806846291c044a17f1f4fc4035013c002cf5da
 * 35e000000a000001261c002e00d11b4e002498461a4a311c1088523008800232023101
 * 341d2cf7d90224301c291c0a2217f1d6fc14364035013c002cf5da1148114940180268
 * d0231b02301c0821fff77bfff812213042461114401840004d4669690d18301c291c08
 * 22d7f727f801b018bc9846a146f0bc01bc0047b03c00027c52950800000002641f0000
 */
struct CurrencyTilemapLayerView {
    u8 unknown_00[0x14];
    u16 *tilemap;
};

struct CurrencyTilemapGameStateView {
    u8 unknown_00[0x1F64];
    u32 currency;
};

extern u16 CurrencyTilemapScratch[] __asm__("data_02003CB0");
/* Three rows of ten frame tiles (0xD000..0xD010); the word after it at
 * 0x089552B8 starts other data. */
extern const u16 CurrencyTilemapFrameTiles[30] __asm__("data_0895527C");
extern struct CurrencyTilemapGameStateView CurrencyTilemapGameState __asm__("g_state_02000000");
extern void WriteCurrencyNumberTilesNarrowArgsView(u16 *dst, u16 count, u32 value, u16 base) __asm__("func_08029DD4");
extern void CopyOrFillCurrencyHalfwordsBiosView(const void *source, void *destination, u32 count) __asm__("func_0814186C");
extern s32 TryStartCurrencyTileDma16PointerView(const void *source, void *destination, u16 count) __asm__("func_08000F48");

/* This renderer uses the currency-specific blank-padded digit helper,
 * not WriteZeroPaddedDecimalTileRow. Keep the final DMA attempt unchecked. */
enum {
    CURRENCY_FRAME_ROWS = 3,
    CURRENCY_FRAME_COLUMNS = 10,
    CURRENCY_FRAME_TILE_ADJUST = 0x52,
    CURRENCY_DIGIT_COLUMNS = 8,
    CURRENCY_DIGIT_TILE_BASE = 0xD000,
    CURRENCY_TILEMAP_ROW_COLUMNS = 32,
    CURRENCY_DIGIT_ROW_COLUMN_OFFSET = 0x21,
    CURRENCY_FRAME_ZERO_FILL_CONTROL = 0x0100000A
};

void UpdateCurrencyTilemapBox(void *layer, void *unused, u16 *buffer,
                   s16 x, s16 y, u8 visible) __asm__("func_08029E48");

void UpdateCurrencyTilemapBox(void *layer, void *unused, u16 *buffer,
                   s16 x, s16 y, u8 visible)
{
    /* The ROM keeps the layer argument in r0 past the stack-argument loads
     * (y is loaded into r1 at 0x08029E54) and copies it to sb only at
     * 0x08029E5A: a local initialised from the parameter, as in
     * src/08016210.c. */
    struct CurrencyTilemapLayerView *window = layer;
    u16 *destination = window->tilemap + (y * CURRENCY_TILEMAP_ROW_COLUMNS + x);
    u16 *work;
    s32 i;
    s32 row;

    if (visible == 0) {
        for (i = 0; i < CURRENCY_FRAME_ROWS; i++) {
            /* The zero-fill idiom of src/08029DD4.c and src/08035AD8.c. */
            u16 clear;
            u16 *fill = &clear;

            *fill = 0;
            CopyOrFillCurrencyHalfwordsBiosView(fill, destination, CURRENCY_FRAME_ZERO_FILL_CONTROL);
            destination += CURRENCY_TILEMAP_ROW_COLUMNS;
        }
    } else {
        work = buffer;
        if (work == 0)
            work = CurrencyTilemapScratch;
        /* One counter serves all three loops (r4 at 0x08029E74, 0x08029E9C
         * and 0x08029EB4); this bound is unsigned (bls at 0x08029EB2),
         * while the row loops compare signed and are reversed (bge). */
        for (i = 0; i < sizeof(CurrencyTilemapFrameTiles) / sizeof(CurrencyTilemapFrameTiles[0]); i++)
            work[i] = CurrencyTilemapFrameTiles[i] + CURRENCY_FRAME_TILE_ADJUST;
        for (i = 0; i < CURRENCY_FRAME_ROWS; i++) {
            CopyOrFillCurrencyHalfwordsBiosView(work, destination, CURRENCY_FRAME_COLUMNS);
            work += CURRENCY_FRAME_COLUMNS;
            destination += CURRENCY_TILEMAP_ROW_COLUMNS;
        }
        WriteCurrencyNumberTilesNarrowArgsView(work, CURRENCY_DIGIT_COLUMNS, CurrencyTilemapGameState.currency, CURRENCY_DIGIT_TILE_BASE);
        row = y * CURRENCY_TILEMAP_ROW_COLUMNS + CURRENCY_DIGIT_ROW_COLUMN_OFFSET;
        destination = window->tilemap + (row + x);
        TryStartCurrencyTileDma16PointerView(work, destination, CURRENCY_DIGIT_COLUMNS);
    }
}
