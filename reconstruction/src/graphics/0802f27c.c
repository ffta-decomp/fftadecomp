#include "graphics/paired_graphics_resources.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802F27C.c
 * Original SHA-256: fa824af3133891b1c0fb91c8f94a98bf789ab927a422f496e799e31f72b71796
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

/* Target: complete [0x0802F27C, 0x0802F35C), 224 bytes. */
typedef void (*PairedGraphicsCopyCallbackView)(void *, const void *, u32);
typedef void (*PairedGraphicsInitializerView)(void *, u32);
typedef struct PairedGraphicsTransferRecordView PairedGraphicsTransferRecordView;
typedef struct {
    u8 unknown_00[0x10];
    u8 *destination;
} PairedGraphicsSurfaceView;

extern PairedGraphicsCopyCallbackView PairedGraphicsCopyCallbacks[] __asm__("data_0836D4BC");
extern PairedGraphicsInitializerView PairedGraphicsInitializers[] __asm__("g_callbacks_0836D4B8");
extern u8 PairedGraphicsPaletteBuffer[] __asm__("data_03003940");
extern u8 PairedGraphicsDecompressionScratch[] __asm__("data_02003CB0");
extern const u8 PairedGraphicsFirstCompressedResource[] __asm__("data_083C4888");
extern const u8 PairedGraphicsSecondCompressedResource[] __asm__("data_083C4C14");
extern PairedGraphicsSurfaceView PairedGraphicsSurface __asm__("data_030008B0");
extern u8 PairedGraphicsDestinationA[] __asm__("data_06015800");
extern u8 PairedGraphicsDestinationB[] __asm__("data_06016C00");
extern u8 *PairedGraphicsOwner __asm__("data_0200F444");
extern const u8 *GetPairedGraphicsPaletteWideIndexView(u32 index) __asm__("func_080CBABC");
extern void DecompressGraphicsResourceVoidView(void *, const void *) __asm__("func_0800543C");
extern PairedGraphicsTransferRecordView *NextPairedGraphicsTransferRecord(void) __asm__("func_0802DFCC");
extern void QueuePairedGraphicsCopy32PointerView(PairedGraphicsTransferRecordView *, const void *, void *, u16) __asm__("func_08000ADC");

/* Palette slots are deliberately copied in order 0, 2, 1. The two
 * decompressed blocks occupy separate scratch regions until DMA consumes them. */
enum {
    PAIRED_PALETTE_SLOT_BYTES = 0x20,
    PAIRED_PALETTE_SECOND_SLOT_OFFSET = 0x20,
    PAIRED_PALETTE_THIRD_SLOT_OFFSET = 0x40,
    PAIRED_PALETTE_SLOT0_RESOURCE = 0x14,
    PAIRED_PALETTE_SLOT2_RESOURCE = 0x16,
    PAIRED_PALETTE_SLOT1_RESOURCE = 0x1A,
    PAIRED_FIRST_DESTINATION_OFFSET = 0x1C00,
    PAIRED_SECOND_SCRATCH_OFFSET = 0x1C00,
    PAIRED_FIRST_GRAPHICS_WORDS = 0x170,
    PAIRED_SECOND_GRAPHICS_WORDS = 0x120,
    PAIRED_GRAPHICS_OWNER_STATE_OFFSET = 0x7DC,
    PAIRED_GRAPHICS_OWNER_STATE_BYTES = 0x34
};


void LoadPairedGraphicsAndPaletteResources(u8 alternate)
{
    PairedGraphicsCopyCallbackView *copy = PairedGraphicsCopyCallbacks;
    u8 *palette = PairedGraphicsPaletteBuffer;
    u8 *buffer;

    copy[0](palette, GetPairedGraphicsPaletteWideIndexView(PAIRED_PALETTE_SLOT0_RESOURCE), PAIRED_PALETTE_SLOT_BYTES);
    copy[0](palette + PAIRED_PALETTE_THIRD_SLOT_OFFSET, GetPairedGraphicsPaletteWideIndexView(PAIRED_PALETTE_SLOT2_RESOURCE), PAIRED_PALETTE_SLOT_BYTES);
    copy[0](palette + PAIRED_PALETTE_SECOND_SLOT_OFFSET, GetPairedGraphicsPaletteWideIndexView(PAIRED_PALETTE_SLOT1_RESOURCE), PAIRED_PALETTE_SLOT_BYTES);
    buffer = PairedGraphicsDecompressionScratch;
    DecompressGraphicsResourceVoidView(buffer, PairedGraphicsFirstCompressedResource);
    QueuePairedGraphicsCopy32PointerView(NextPairedGraphicsTransferRecord(), buffer,
                 PairedGraphicsSurface.destination + PAIRED_FIRST_DESTINATION_OFFSET, PAIRED_FIRST_GRAPHICS_WORDS);
    buffer = PairedGraphicsDecompressionScratch + PAIRED_SECOND_SCRATCH_OFFSET;
    DecompressGraphicsResourceVoidView(buffer, PairedGraphicsSecondCompressedResource);
    QueuePairedGraphicsCopy32PointerView(NextPairedGraphicsTransferRecord(), buffer,
                 alternate ? PairedGraphicsDestinationB : PairedGraphicsDestinationA, PAIRED_SECOND_GRAPHICS_WORDS);
    PairedGraphicsInitializers[0](PairedGraphicsOwner + PAIRED_GRAPHICS_OWNER_STATE_OFFSET, PAIRED_GRAPHICS_OWNER_STATE_BYTES);
}
