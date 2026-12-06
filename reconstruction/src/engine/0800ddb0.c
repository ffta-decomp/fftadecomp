#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0800DDB0.c; SHA256 ce54879719f480a6ab14b7bc263baa3bb9e22918cdedd97db0dcd723ef10d691; original notices retained. */

typedef struct ScanlineEffect ScanlineEffect;

extern void func_0800C720(ScanlineEffect *effect, u16 *destination, u8 stride);

void func_0800DDB0(void *effect, u16 *destination)
{
    func_0800C720(effect, destination, 2);
}
