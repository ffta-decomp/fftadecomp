#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/08031348/08031348.c; original notices retained, no additional license grant. */

// Complete target [0x08031348, 0x080314C8): 384 bytes, 131 instructions
// and 20 literal words.

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 width;
    u8 height;
    u8 *tiles;
    void *destination;
} ScreenGraphicsLayerView;

extern ScreenGraphicsLayerView ScreenGraphicsLayer0 __asm__("data_03000E60");
extern ScreenGraphicsLayerView ScreenGraphicsLayer1 __asm__("data_03000E80");
extern ScreenGraphicsLayerView ScreenGraphicsLayer2 __asm__("data_030008B0");
extern ScreenGraphicsLayerView ScreenGraphicsLayer3 __asm__("data_03000990");
extern u8 ScreenGraphicsDecodeScratch[] __asm__("data_02003CB0");
extern u8 ScreenGraphicsPaletteBuffer[] __asm__("data_03003860");
extern u8 ScreenGraphicsDestination0[] __asm__("data_06008000");
extern u8 ScreenGraphicsDestination2[] __asm__("data_06008A40");
extern u8 ScreenGraphicsDestination1[] __asm__("data_06010000");
extern u8 ScreenGraphicsDestination3[] __asm__("data_06010100");
extern u8 ScreenGraphicsDestination4[] __asm__("data_060134C0");
extern u8 ScreenGraphicsDestination5[] __asm__("data_06010E40");
extern const u8 ScreenIndexedGraphicsResource0[] __asm__("data_083A94CC");
extern const u8 ScreenIndexedGraphicsResource1[] __asm__("data_083A93AC");
extern const u8 ScreenByteStreamGraphicsResource0[] __asm__("data_083AD5F8");
extern const u8 ScreenByteStreamGraphicsResource1[] __asm__("data_083ADB08");
extern const u8 ScreenIndexedGraphicsResource2[] __asm__("data_083AA184");
extern const u8 ScreenByteStreamGraphicsResource2[] __asm__("data_083AE194");

extern void DecodeScreenIndexedGraphicsWideArgsVoidView(const void *source, void *destination, u32 start,
                          u32 count) __asm__("func_08005318");
extern u32 DecompressScreenGraphicsByteStream(void *destination, const void *source) __asm__("func_0800543C");
extern void CopyScreenGraphicsWordsFastBiosView(const void *source, void *destination, u32 control) __asm__("func_08141868");
extern void CopyOrFillScreenGraphicsBiosView(const void *source, void *destination, u32 control) __asm__("func_0814186C");
extern void LoadScreenPaletteWorkingBanks(u32 update) __asm__("func_080314C8");

/* Keep all five halfword fill slots and both word fill slots separate.
 * Decoding reuses one scratch region only after each synchronous BIOS copy. */
enum {
    SCREEN_GRAPHICS_SOURCE_FIXED = 0x01000000,
    SCREEN_GRAPHICS_TILE_CLEAR_CONTROL = 0x01004000,
    SCREEN_GRAPHICS_COPY_WORDS_0 = 0x290,
    SCREEN_GRAPHICS_COPY_WORDS_1 = 0x40,
    SCREEN_GRAPHICS_COPY_WORDS_2 = 0x318,
    SCREEN_GRAPHICS_COPY_WORDS_3 = 0x220,
    SCREEN_GRAPHICS_COPY_WORDS_4 = 0x5A0,
    SCREEN_GRAPHICS_COPY_WORDS_5 = 0x500,
    SCREEN_GRAPHICS_PALETTE_BANK_BYTES = 0x200,
    SCREEN_GRAPHICS_PALETTE_CLEAR_CONTROL = 0x05000080
};

void InitializeScreenGraphicsResources(void) __asm__("func_08031348");

void InitializeScreenGraphicsResources(void)
{
    u8 *buffer = ScreenGraphicsDecodeScratch;
    u16 fill0;
    u16 fill1;
    u16 fill2;
    u16 fill3;
    u16 fill4;
    u16 *source0;
    u16 *source1;
    u16 *source2;
    u16 *source3;
    u16 *source4;
    u32 zero0;
    u32 zero1;

    source0 = &fill0;
    *source0 = 0;
    CopyOrFillScreenGraphicsBiosView(source0, ScreenGraphicsLayer0.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (ScreenGraphicsLayer0.width * ScreenGraphicsLayer0.height));
    source1 = &fill1;
    *source1 = 0;
    CopyOrFillScreenGraphicsBiosView(source1, ScreenGraphicsLayer1.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (ScreenGraphicsLayer1.width * ScreenGraphicsLayer1.height));
    source2 = &fill2;
    *source2 = 0;
    CopyOrFillScreenGraphicsBiosView(source2, ScreenGraphicsLayer2.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (ScreenGraphicsLayer2.width * ScreenGraphicsLayer2.height));
    source3 = &fill3;
    *source3 = 0;
    CopyOrFillScreenGraphicsBiosView(source3, ScreenGraphicsLayer3.destination,
                  SCREEN_GRAPHICS_SOURCE_FIXED | (ScreenGraphicsLayer3.width * ScreenGraphicsLayer3.height));
    source4 = &fill4;
    *source4 = 0;
    CopyOrFillScreenGraphicsBiosView(source4, ScreenGraphicsLayer0.tiles, SCREEN_GRAPHICS_TILE_CLEAR_CONTROL);

    DecodeScreenIndexedGraphicsWideArgsVoidView(ScreenIndexedGraphicsResource0, buffer, 0, 0);
    CopyScreenGraphicsWordsFastBiosView(buffer, ScreenGraphicsDestination0, SCREEN_GRAPHICS_COPY_WORDS_0);
    DecodeScreenIndexedGraphicsWideArgsVoidView(ScreenIndexedGraphicsResource1, buffer, 0, 0);
    CopyScreenGraphicsWordsFastBiosView(buffer, ScreenGraphicsDestination1, SCREEN_GRAPHICS_COPY_WORDS_1);
    DecompressScreenGraphicsByteStream(buffer, ScreenByteStreamGraphicsResource0);
    CopyScreenGraphicsWordsFastBiosView(buffer, ScreenGraphicsDestination2, SCREEN_GRAPHICS_COPY_WORDS_2);
    DecompressScreenGraphicsByteStream(buffer, ScreenByteStreamGraphicsResource1);
    CopyScreenGraphicsWordsFastBiosView(buffer, ScreenGraphicsDestination3, SCREEN_GRAPHICS_COPY_WORDS_3);
    DecodeScreenIndexedGraphicsWideArgsVoidView(ScreenIndexedGraphicsResource2, buffer, 0, 0);
    CopyScreenGraphicsWordsFastBiosView(buffer, ScreenGraphicsDestination4, SCREEN_GRAPHICS_COPY_WORDS_4);
    DecompressScreenGraphicsByteStream(buffer, ScreenByteStreamGraphicsResource2);
    CopyScreenGraphicsWordsFastBiosView(buffer, ScreenGraphicsDestination5, SCREEN_GRAPHICS_COPY_WORDS_5);

    zero0 = 0;
    CopyOrFillScreenGraphicsBiosView(&zero0, ScreenGraphicsPaletteBuffer, SCREEN_GRAPHICS_PALETTE_CLEAR_CONTROL);
    zero1 = 0;
    CopyOrFillScreenGraphicsBiosView(&zero1, ScreenGraphicsPaletteBuffer + SCREEN_GRAPHICS_PALETTE_BANK_BYTES, SCREEN_GRAPHICS_PALETTE_CLEAR_CONTROL);
    LoadScreenPaletteWorkingBanks(0);
}
