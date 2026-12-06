#include "engine/resource_token_decoder.h"
#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08022298.c; SHA256 5f71a26c09c4625676971909d05ac9e6d6651b6437058275a937baa4497045f0; original notices retained. */


extern u32 RunResourceBackreferenceCallback(ResourceTokenDecoder *decoder)
    __asm__("func_08022748");
extern u32 RunResourceInitializeCallback(ResourceTokenDecoder *decoder)
    __asm__("func_08022770");
extern u32 RunResourceFillFFCallback(ResourceTokenDecoder *decoder)
    __asm__("func_08022794");
extern u32 RunResourceLiteralCopyCallback(ResourceTokenDecoder *decoder)
    __asm__("func_080227BC");

/* These are source-local callback views; selected handler bodies retain their
 * narrower context views. The initialize callback targets RAM; its fill value
 * is unconfirmed. This stream differs from DecompressResourceByteStream. */
enum {
    RESOURCE_TOKEN_SHORT_BACKREF = 0x80,
    RESOURCE_TOKEN_LITERAL_RUN = 0x40,
    RESOURCE_TOKEN_SHORT_INITIALIZE_RUN = 0x20,
    RESOURCE_TOKEN_MEDIUM_BACKREF = 0x10,
    RESOURCE_TOKEN_LONG_BACKREF = 0,
    RESOURCE_TOKEN_LONG_FF_RUN = 1,
    RESOURCE_TOKEN_LONG_INITIALIZE_RUN = 2,
    RESOURCE_TOKEN_LOW7_MASK = 0x7F,
    RESOURCE_TOKEN_LOW6_MASK = 0x3F,
    RESOURCE_TOKEN_LOW5_MASK = 0x1F,
    RESOURCE_TOKEN_LOW4_MASK = 0xF,
    RESOURCE_TOKEN_LENGTH_HIGH_MASK = 0xF0
};


/* Complete [0x08022298, 0x080223B2): 282 bytes, 129 instructions.
 * Starts a decoder on a compressed stream and decodes its first token. */
void InitializeResourceTokenDecoder(ResourceTokenDecoder *decoder, u8 *output, const u8 *input, s32 size)
{
    const u8 *cursor;
    u32 *distance;
    u8 header;
    ResourceTokenHandler handler;

    decoder->input = input;
    decoder->output = output;
    decoder->remaining = size;

    cursor = decoder->input;
    /* The ROM forms decoder + 0x10 ahead of the header read (0x080222A4) and
     * the 0x80 token stores through it (0x080222EC).  The same token decoder
     * at 0x080223DA and 0x080224F6 forms it at the same point. */
    distance = &decoder->distance;
    header = *cursor;

    if (header & RESOURCE_TOKEN_SHORT_BACKREF)
    {
        u16 offset;

        decoder->length = ((header & RESOURCE_TOKEN_LOW7_MASK) >> 2) + 3;
        offset = *++cursor;
        offset |= (header & 1) ? 0x100 : 0;
        offset |= (header & 2) ? 0x200 : 0;
        *distance = offset + 1;
        cursor++;
        decoder->input = cursor;
        handler = RunResourceBackreferenceCallback;
    }
    else if (header & RESOURCE_TOKEN_LITERAL_RUN)
    {
        decoder->length = (header & RESOURCE_TOKEN_LOW6_MASK) + 1;
        cursor++;
        decoder->input = cursor;
        handler = RunResourceLiteralCopyCallback;
    }
    else if (header & RESOURCE_TOKEN_SHORT_INITIALIZE_RUN)
    {
        decoder->length = (header & RESOURCE_TOKEN_LOW5_MASK) + 2;
        cursor++;
        decoder->input = cursor;
        handler = RunResourceInitializeCallback;
    }
    else if (header & RESOURCE_TOKEN_MEDIUM_BACKREF)
    {
        u32 next;

        next = *++cursor;
        decoder->length = ((header & RESOURCE_TOKEN_LOW4_MASK) | ((next >> 2) & RESOURCE_TOKEN_LENGTH_HIGH_MASK)) + 4;
        *distance = (((next & RESOURCE_TOKEN_LOW6_MASK) << 8) | *++cursor) + 1;
        cursor++;
        decoder->input = cursor;
        handler = RunResourceBackreferenceCallback;
    }
    else if (header == RESOURCE_TOKEN_LONG_INITIALIZE_RUN)
    {
        decoder->length = *++cursor + 3;
        cursor++;
        decoder->input = cursor;
        handler = RunResourceInitializeCallback;
    }
    else if (header == RESOURCE_TOKEN_LONG_BACKREF)
    {
        decoder->length = *++cursor + 5;
        cursor++;
        *distance = (*(const u16 *)cursor + 1) & 0xFFFF;
        cursor += 2;
        decoder->input = cursor;
        handler = RunResourceBackreferenceCallback;
    }
    else if (header == RESOURCE_TOKEN_LONG_FF_RUN)
    {
        decoder->length = cursor[1] + 3;
        cursor += 2;
        decoder->input = cursor;
        handler = RunResourceFillFFCallback;
    }
    else
        handler = 0;

    decoder->handler = handler;
}
