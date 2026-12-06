#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08092180.c; original SHA256 efe20a9b748fa5acbd822cbb9401eb4a53f8f135f6987233ea0e69a8a8947996; original notices retained; no additional license grant. */

typedef struct {
    u8 *scanlines;
    s16 center;
    s16 limit;
    s16 position;
    u16 unknown_0A;
    u16 mode;
} ScanlineContext;

extern void func_08022854(u8 *allocation);

void func_08092180(ScanlineContext *context)
{
    func_08022854(context->scanlines);
    func_08022854((u8 *)context);
}
