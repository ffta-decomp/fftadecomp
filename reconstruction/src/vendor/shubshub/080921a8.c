#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/080921A8.c; original SHA256 5e6c61000eae8110afc1921882c301744e0e1e99d6e007af2e8336e7c9fee411; original notices retained; no additional license grant. */

typedef struct {
    u8 *scanlines;
    s16 center;
    s16 limit;
    s16 position;
    u16 unknown_0A;
    u16 mode;
} ScanlineContext;

void func_080921A8(ScanlineContext *context)
{
    context->mode = 2;
}
