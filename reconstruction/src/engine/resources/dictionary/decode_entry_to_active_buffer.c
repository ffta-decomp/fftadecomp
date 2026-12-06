#include "engine/resource_dictionary.h"
extern u32 data_03002BB0;
extern u32 data_03002BB8;


/* Decode one literal/dictionary-reference entry into the active byte buffer.
 * The caller supplies output/count slots; original length modes and wraps stay. */


int DecodeDictionaryEntryToActiveBuffer(const u8 *input, const u8 *header)
{
    register const u8 *source asm("r5") = input;
    register const u8 *dictionary asm("r12") = header;
    register u32 produced asm("r10") = 0;
    register u32 mode asm("r1");
    register u32 saved_mode asm("r3");
    register u32 bits asm("r4");
    register u32 header_length asm("r2");
    u32 expected;
    volatile int mask;
    volatile int shift;
    /* Preserve the native IP cursor at its actual input phase. */
    asm("" : : "r" (dictionary), "r" (source));
    asm("" : : "r" (produced));
    mode = *header;
    saved_mode = mode;
    {
        register u32 byte_step asm("r2") = 1;
        dictionary += byte_step;
        {
            register const u8 *width_byte asm("r6") = dictionary;
            /* The same initialized step survives this actual byte load. */
            asm("" : "+r" (byte_step) : "r" (width_byte));
            bits = *width_byte;
        }
        dictionary += byte_step;
    }
    header_length = 0;
    if (mode <= 2) {
        register const u8 *length_bytes asm("r2") = dictionary;
        u32 high_byte;
        register u32 header_step asm("r6");
        asm("" : : "r" (length_bytes));
        high_byte = length_bytes[0] << 8;
        header_length = length_bytes[1];
        header_length |= high_byte;
        header_step = 2;
        asm("" : "+r" (header_step));
        dictionary += header_step;
    }
    mask = 0xffff;
    {
        u32 amount = bits + 1;
        register int working_mask asm("r6") = mask;
        register u32 normalized_mask asm("r0");
        asm("" : : "r" (working_mask));
        working_mask >>= amount;
        asm("" : : "r" (working_mask));
        normalized_mask = (u16)working_mask;
        asm("" : : "r" (normalized_mask));
        mask = normalized_mask;
    }
    /* The original byte mode survives mask construction in R1. */
    asm("" : : "r" (mode), "r" (header_length), "r" (saved_mode), "r" (bits));
    if (mode == 0) {
        expected = header_length;
    } else {
        if (saved_mode != 3) {
failed:
            return 0;
        }
        {
            u32 high_byte = source[0] << 8;
            register u32 packed_length asm("r1") = source[1];
            packed_length |= high_byte;
            /* Finish the original low-register packed word before saving R8. */
            asm("" : : "l" (packed_length));
            expected = packed_length;
        }
        source += 2;
    }
    if (produced == expected)
        return 1;
    shift = 8 - bits;
    do {
        register u32 token asm("r1");
        token = *source;
        asm("" : : "r" (token));
        if (token & 0x80) {
            u32 length = (token & 0x7f) + 1;
            u32 terminal;
            register u32 previous_count asm("r2");
            register u32 normalized_count asm("r0");
            /* Keep the native fullword run length before countdown narrowing. */
            asm("" : "+l" (length));
            ++source;
            previous_count = produced;
            asm("" : : "r" (previous_count));
            normalized_count = (u16)(previous_count + length);
            asm("" : : "r" (normalized_count));
            produced = normalized_count;
            length = (u16)(length - 1);
            /* Original terminal is a low word defined in this run arm. */
            terminal = 0xffff;
            asm("" : "+l" (terminal));
            while (length != terminal) {
                u8 value = *source++;
                u32 count = *(u32 *)(&data_03002BB0);
                u8 *output = *(u8 **)(&data_03002BB8);
                output[count] = value;
                *(u32 *)(&data_03002BB0) = count + 1;
                length = (u16)(length - 1);
            }
        } else {
            register u32 reference_token asm("r1");
            u32 length;
            register int quotient asm("r3");
            register int shift_amount asm("r0");
            register u32 packed_length_word asm("r0");
            register u32 length_bias asm("r2");
            u32 offset;
            register u32 packed_offset asm("r4");
            register u32 selection_mask asm("r6");
            const u8 *volatile next_source;
            register u32 terminal asm("r2");
            /* Original reference arm reloads from the retained source address. */
            asm("" : "+r" (source));
            reference_token = source[0];
            quotient = (int)(reference_token << 1);
            shift_amount = shift;
            asm("" : : "r" (reference_token), "r" (quotient), "r" (shift_amount));
            quotient >>= shift_amount;
            packed_length_word = (u32)quotient << 16;
            length_bias = 0x00030000u;
            asm("" : "+r" (packed_length_word) : "r" (length_bias));
            packed_length_word += length_bias;
            length = packed_length_word >> 16;
            reference_token <<= 8;
            packed_offset = source[1];
            packed_offset |= reference_token;
            selection_mask = mask;
            asm("" : : "r" (packed_offset), "r" (selection_mask));
            packed_offset &= selection_mask;
            asm("" : : "r" (packed_offset));
            offset = packed_offset;
            produced = (u16)(produced + length);
            length = (u16)(length - 1);
            next_source = source + 2;
            terminal = 0xffff;
            asm("" : "+l" (terminal));
            if (length != terminal) {
                register u32 *count_slot asm("r5") = (u32 *)(&data_03002BB0);
                register u8 **output_address asm("r6");
                register u8 **output_slot asm("r9");
                register u32 loop_terminal asm("r7");
                asm("" : : "r" (count_slot));
                output_address = (u8 **)(&data_03002BB8);
                asm("" : : "r" (output_address));
                output_slot = output_address;
                asm("" : : "r" (output_slot));
                loop_terminal = terminal;
                asm("" : : "r" (loop_terminal));
                do {
                u32 index = offset;
                u8 value;
                register u32 address asm("r1");
                u32 count;
                u8 *output;
                register u8 **active_output_slot asm("r6");
                offset = (u16)(offset + 1);
                address = index;
                address += (u32)dictionary;
                asm("" : : "r" (address));
                value = *(const u8 *)address;
                count = *count_slot;
                active_output_slot = output_slot;
                asm("" : : "r" (active_output_slot));
                output = *active_output_slot;
                output[count] = value;
                *count_slot = count + 1;
                length = (u16)(length - 1);
                } while (length != loop_terminal);
            }
            source = next_source;
        }
        if (produced > expected)
            goto failed;
    } while (produced != expected);
    return 1;
}
