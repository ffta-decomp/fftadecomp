#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0800C658.c; original SHA256 e96a5858a29791bb4007182692e9ef84a2cdeb27802c79d9095178272d127ff0; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x0C];
    u16 flags;
} ScanlineTask;

void func_0800C658(ScanlineTask *task)
{
    task->flags &= ~(1 | 4);
}
