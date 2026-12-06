/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/08147A44.c
 * Original SHA-256: dba5925e726ff8e4340a8eb473552dc410f166fa313cb16c57cdd4f08e5f4eae
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    const void *source;
    void *destination;
    u32 control;
} PaletteDmaRegisters;

extern PaletteDmaRegisters PaletteDma0 __asm__("data_040000B0");
extern u8 PaletteBuffer[] __asm__("data_03003860");

/* Complete [0x08147A44, 0x08147A7C): 56 bytes, 21 instructions. */
void UploadPaletteBufferDma0(void) __asm__("func_08147A44");

void UploadPaletteBufferDma0(void)
{
    /* Preserve source/destination/control writes, readback and busy polling. */
    volatile PaletteDmaRegisters *dma = &PaletteDma0;

    dma->source = PaletteBuffer;
    dma->destination = (void *)0x05000000;
    dma->control = 0x84000100;
    (void)dma->control;
    while (dma->control & 0x80000000)
        ;
}
