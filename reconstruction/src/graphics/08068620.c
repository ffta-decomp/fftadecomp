#include "graphics/strided_rows.h"
struct StridedHalfwordRowsView {
    unsigned char unknown00[8];
    unsigned char *destination;
    unsigned char unknown0c[6];
    unsigned char halfword_count;
};
extern void BiosCpuSetHalfwordView(const void *source, void *destination, unsigned int control) __asm__("RetailCall_0814186c");

/* Clear eight rows at a fixed byte stride. The halfword count is reloaded
 * for each BIOS call; keep the original zero slot and register constraints. */
enum {
    STRIDED_ROWS_CONTEXT_OFFSET = 80,
    STRIDED_CLEAR_ROW_COUNT = 8,
    STRIDED_CLEAR_BYTE_STRIDE = 64,
    BIOS_CPU_SET_SOURCE_FIXED = 0x01000000
};


void ClearEightStridedHalfwordRows(void *context)
{
    register struct StridedHalfwordRowsView *transfer asm("r5") = (struct StridedHalfwordRowsView *)((char *)context + STRIDED_ROWS_CONTEXT_OFFSET);
    unsigned char *destination;
    u16 zero;
    u16 *scratch = &zero;
    int remaining;
    register unsigned int zero_value asm("r8");
    asm("" : "+r" (transfer));
    destination = transfer->destination;
    asm("" : "+r" (scratch));
    remaining = STRIDED_CLEAR_ROW_COUNT - 1;
    zero_value = 0;
    asm("" : "+r" (zero_value) : "r" (remaining));
    for (; remaining >= 0; remaining--) {
        unsigned int control;
        register unsigned int fill_bit asm("r0");
        *scratch = zero_value;
        control = transfer->halfword_count;
        fill_bit = BIOS_CPU_SET_SOURCE_FIXED;
        asm("" : "+r" (fill_bit) : "r" (control));
        BiosCpuSetHalfwordView(&zero, destination, control | fill_bit);
        destination += STRIDED_CLEAR_BYTE_STRIDE;
    }
}
