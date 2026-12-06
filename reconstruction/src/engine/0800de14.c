#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0800DE14.c; SHA256 7e3e5b1826bdfed8bbb307da4a2f5da20cb3441450e929229ed51be30e74cc94; original notices retained. */

typedef struct ScanlineEffect ScanlineEffect;

extern void func_0800C804(ScanlineEffect *effect, u16 *destination, u8 stride);

void func_0800DE14(void *effect, u16 *destination)
{
    func_0800C804(effect, destination, 2);
}
