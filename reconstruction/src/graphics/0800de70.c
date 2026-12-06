#include "ffta/unsigned_types.h"
enum {
    INTERLEAVE_PLANE_HALFWORD_COUNT = 160,
    INTERLEAVE_BYTE_MASK = 0xFF,
};

struct __attribute__((packed)) InterleavedPlanePairBytesView {
    unsigned int first_low : 8;
    unsigned int first_high : 8;
    unsigned int second_low : 8;
    unsigned int second_high : 8;
};

void Interleave160HalfwordPlanePairs(const u16 *planes, volatile unsigned char *interleaved_output) __asm__("Buffer55_0000DE70");

void Interleave160HalfwordPlanePairs(const u16 *planes, volatile unsigned char *interleaved_output)
{
    register const u16 *first_plane asm("r6") = planes;
    register volatile unsigned char *destination asm("r4") = interleaved_output;
    unsigned char pair_index = 0;
    unsigned int byte_mask = INTERLEAVE_BYTE_MASK;
    const u16 *second_plane;
    asm("" : "+r" (first_plane), "+r" (byte_mask));
    second_plane = first_plane + INTERLEAVE_PLANE_HALFWORD_COUNT;
    do {
        unsigned int plane_byte_offset = (unsigned int)pair_index * 2;
        unsigned int source_byte_address = (unsigned int)first_plane + plane_byte_offset;
        unsigned int halfword_value = *(const u16 *)source_byte_address;
        register unsigned int high_byte_working asm("r2") = halfword_value << 16;
        register unsigned int low_byte_working asm("r0");
        asm("" : "+r" (high_byte_working) : "r" (halfword_value));
        low_byte_working = byte_mask;
        asm("" : "+r" (low_byte_working) : "r" (halfword_value));
        low_byte_working &= halfword_value;
        asm("" : : "r" (low_byte_working));
        (void)destination[0];
        destination[0] = low_byte_working;
        high_byte_working >>= 24;
        (void)destination[1];
        destination[1] = high_byte_working;

        halfword_value = second_plane[pair_index];
        high_byte_working = halfword_value << 16;
        asm("" : "+r" (high_byte_working) : "r" (halfword_value));
        low_byte_working = byte_mask;
        asm("" : "+r" (low_byte_working) : "r" (halfword_value));
        low_byte_working &= halfword_value;
        asm("" : : "r" (low_byte_working));
        (void)destination[2];
        destination[2] = low_byte_working;
        high_byte_working >>= 24;
        (void)destination[3];
        destination[3] = high_byte_working;

        pair_index++;
        destination += 4;
    } while (pair_index <= INTERLEAVE_PLANE_HALFWORD_COUNT - 1);
}
