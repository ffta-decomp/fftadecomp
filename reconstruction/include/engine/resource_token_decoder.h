#ifndef FFTA_RESOURCE_TOKEN_DECODER_H
#define FFTA_RESOURCE_TOKEN_DECODER_H
#include "ffta/types.h"
typedef struct ResourceTokenDecoder ResourceTokenDecoder;
typedef u32 (*ResourceTokenHandler)(ResourceTokenDecoder *decoder);
struct ResourceTokenDecoder {
    const u8 *input;
    u8 *output;
    s32 remaining;
    u32 length;
    u32 distance;
    ResourceTokenHandler handler;
};
void InitializeResourceTokenDecoder(ResourceTokenDecoder *decoder, u8 *output,
                                    const u8 *input, s32 size)
    __asm__("func_08022298");
#endif
