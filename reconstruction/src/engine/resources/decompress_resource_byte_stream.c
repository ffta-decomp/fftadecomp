#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0800543C.c; SHA256 53f49921c593da50c783eb618d0e57bcd5d3faa1f926ca8cc543d95809925355; original notices retained. */

/* 0x0800543C-0x0800588C: 1104 bytes.  Decompresses a big-endian length and a
 * command stream: back-references (0x80, 0x10, 0), literal runs (0x40), zero
 * runs (0x20, 2) and 0xFF runs (1).  Returns the decompressed length. */

/* The ROM holds this aligned copy four times (0x080054A0, 0x08005540,
 * 0x08005674, 0x08005718) and the fill below three times (0x080055E8,
 * 0x080057BA, 0x0800581C).  In the back-reference callers the trailing
 * `*input++` takes effect after the size argument is bound and before the
 * size test (mov r3, ip then adds r7, #1 at 0x080054A0, 0x08005674,
 * 0x08005718): the argument sequence point of a call. */
enum {
    RESOURCE_STREAM_LENGTH_BYTES = 4,
    RESOURCE_CMD_SHORT_BACKREF = 0x80,
    RESOURCE_CMD_LITERAL_RUN = 0x40,
    RESOURCE_CMD_SHORT_ZERO_RUN = 0x20,
    RESOURCE_CMD_MEDIUM_BACKREF = 0x10,
    RESOURCE_CMD_LONG_BACKREF = 0,
    RESOURCE_CMD_LONG_FF_RUN = 1,
    RESOURCE_CMD_LONG_ZERO_RUN = 2,
    RESOURCE_CMD_LOW3_MASK = 7,
    RESOURCE_CMD_LOW4_MASK = 15,
    RESOURCE_CMD_LOW5_MASK = 31,
    RESOURCE_CMD_LOW6_MASK = 63,
    RESOURCE_MEDIUM_LENGTH_HIGH_MASK = 0x30,
};

static inline void CopyAlignedResourceBytes(void *destination, const u8 *from, u32 size)
{
    if (size) {
        u8 *to = destination;

        if (((u32)from - (u32)to) & 3) {
            while (size--)
                *to++ = *from++;
        } else {
            u32 words;

            if ((u32)to & 1) {
                *to++ = *from++;
                size--;
            }
            if (size > 1 && ((u32)to & 2)) {
                *(u16 *)to = *(const u16 *)from;
                from += 2;
                to += 2;
                size -= 2;
            }
            words = size >> 2;
            while (words--) {
                *(u32 *)to = *(const u32 *)from;
                from += 4;
                to += 4;
            }
            if (size & 2) {
                *(u16 *)to = *(const u16 *)from;
                from += 2;
                to += 2;
            }
            if (size & 1)
                *to = *from;
        }
    }
}

/* The fill word is formed after the size test (0x080055F0, 0x080057C0,
 * 0x08005822). */
static inline void FillAlignedResourceBytes(void *destination, u8 value, u32 size)
{
    if (size) {
        u32 fill = value * 0x01010101u;
        u8 *to = destination;
        u32 words;

        if ((u32)to & 1) {
            *to++ = fill;
            size--;
        }
        if (size > 1 && ((u32)to & 2)) {
            *(u16 *)to = fill;
            to += 2;
            size -= 2;
        }
        words = size >> 2;
        while (words--) {
            *(u32 *)to = fill;
            to += 4;
        }
        if (size & 2) {
            *(u16 *)to = fill;
            to += 2;
        }
        if (size & 1)
            *to = fill;
    }
}

u32 DecompressResourceByteStream(void *destination, const u8 *source) __asm__("func_0800543C");

u32 DecompressResourceByteStream(void *destination, const u8 *source)
{
    u32 unpacked_byte_count = (u32)source[0] << 24;
    const u8 *input_cursor;
    u8 *output_base;
    u32 output_bytes_written;

    unpacked_byte_count |= (u32)source[1] << 16;
    unpacked_byte_count |= (u32)source[2] << 8;
    unpacked_byte_count |= (u32)source[3];
    input_cursor = source + RESOURCE_STREAM_LENGTH_BYTES;
    output_base = destination;
    output_bytes_written = 0;
    /* Every command adds its own output length; the ROM keeps one shared
     * `add sb, ip` tail at 0x08005870. */
    while (output_bytes_written < unpacked_byte_count) {
        u8 opcode = *input_cursor++;
        u32 length;
        u32 command_extra;

        if (opcode & RESOURCE_CMD_SHORT_BACKREF) {
            u8 *output;

            length = ((opcode >> 3) & RESOURCE_CMD_LOW4_MASK) + 3;
            output = output_base + output_bytes_written;
            CopyAlignedResourceBytes(output, output - ((opcode & RESOURCE_CMD_LOW3_MASK) << 8) - *input_cursor++ - 1, length);
            output_bytes_written += length;
        } else if (opcode & RESOURCE_CMD_LITERAL_RUN) {
            u8 *output;

            length = (opcode & RESOURCE_CMD_LOW6_MASK) + 1;
            output = output_base + output_bytes_written;
            CopyAlignedResourceBytes(output, input_cursor, length);
            output_bytes_written += length;
            input_cursor += length;
        } else if (opcode & RESOURCE_CMD_SHORT_ZERO_RUN) {
            u8 *output;

            length = (opcode & RESOURCE_CMD_LOW5_MASK) + 2;
            output = output_base + output_bytes_written;
            FillAlignedResourceBytes(output, 0, length);
            output_bytes_written += length;
        } else if (opcode & RESOURCE_CMD_MEDIUM_BACKREF) {
            u8 *output;

            command_extra = *input_cursor++;
            length = ((opcode & RESOURCE_CMD_LOW4_MASK) | ((command_extra >> 2) & RESOURCE_MEDIUM_LENGTH_HIGH_MASK)) + 4;
            output = output_base + output_bytes_written;
            CopyAlignedResourceBytes(output, output - (((command_extra & RESOURCE_CMD_LOW6_MASK) << 8) | *input_cursor++) - 1, length);
            output_bytes_written += length;
        } else {
            switch (opcode) {
            case RESOURCE_CMD_LONG_BACKREF: {
                u8 *output;

                length = *input_cursor++ + 5;
                command_extra = *input_cursor++;
                output = output_base + output_bytes_written;
                CopyAlignedResourceBytes(output, output - ((command_extra << 8) | *input_cursor++) - 1, length);
                output_bytes_written += length;
                break;
            }
            case RESOURCE_CMD_LONG_FF_RUN: {
                u8 *output;

                length = *input_cursor++ + 3;
                output = output_base + output_bytes_written;
                FillAlignedResourceBytes(output, 0xFF, length);
                output_bytes_written += length;
                break;
            }
            case RESOURCE_CMD_LONG_ZERO_RUN: {
                u8 *output;

                length = *input_cursor++ + 3;
                output = output_base + output_bytes_written;
                FillAlignedResourceBytes(output, 0, length);
                output_bytes_written += length;
                break;
            }
            }
        }
    }
    return unpacked_byte_count;
}
