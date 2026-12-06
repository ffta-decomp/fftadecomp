#include "ffta/types.h"

enum {
    ALPHA_BLEND_SCANLINE_COUNT = 160,
    ALPHA_BLEND_PAYLOAD_BYTES = 320,
    ALPHA_BLEND_REGISTER_BYTES = 2,
};
typedef struct ScanlineTask ScanlineTask;
typedef void (*ScanlineCallback)(void *payload, u16 *output);

#include "abi/symbolized/0800d61c.h"

extern ScanlineTask *CreateBlendScanlineTask(
    ScanlineCallback callback, u16 payload_bytes, u16 element_size, u16 *destination);
extern volatile u8 *GetBlendScanlineBuffer(const ScanlineTask *task);



extern void CopyAlphaBlendScanlines(void *payload, u16 *output)
    __asm__("func_0800DEC0");

ScanlineTask *CreateUniformAlphaBlendScanlines(u32 eva_word, u32 evb_word)
    __asm__("CoreDependency29_0000D61C");

ScanlineTask *CreateUniformAlphaBlendScanlines(u32 eva_word, u32 evb_word)
{
    register u32 eva_byte ;
    register u32 evb_byte ;
    ScanlineTask *task;
    volatile u8 *buffer;
    volatile u8 *eva_output;
    volatile u8 *evb_output;
    s32 row;

    eva_byte = (u8)eva_word;

    evb_byte = (u8)evb_word;

    task = CreateBlendScanlineTask(CopyAlphaBlendScanlines,
                                   ALPHA_BLEND_PAYLOAD_BYTES,
                                   ALPHA_BLEND_REGISTER_BYTES, (u16 *)0x04000052);
    buffer = GetBlendScanlineBuffer(task);
    evb_output = buffer + 1;
    eva_output = buffer;
    row = ALPHA_BLEND_SCANLINE_COUNT - 1;
    do {
        (void)*eva_output;
        *eva_output = eva_byte;
        (void)*evb_output;
        *evb_output = evb_byte;
        evb_output += 2;
        eva_output += 2;
        --row;
    } while (row >= 0);
    return task;
}
