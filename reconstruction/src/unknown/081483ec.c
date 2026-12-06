#include "ffta/types.h"

extern u32 DivideUnsigned(u32 numerator, u32 denominator);

u16 ScaleGrayscaleColour(u16 colour, u16 red_gain, u16 green_gain, u16 blue_gain)
    asm("CoreLibrary42_001483EC");

u16 ScaleGrayscaleColour(u16 colour, u16 red_gain, u16 green_gain, u16 blue_gain)
{
    u32 red = colour & 0x001f;
    u32 green = (colour & 0x03e0) >> 5;
    u32 blue = (colour & 0x7c00) >> 10;
    register u32 returned_average asm ("r4") = DivideUnsigned(red + green + blue, 3);
    register u32 average asm ("r2");

    asm ("" : "+r" (returned_average));
    average = returned_average;
    asm ("" : "+r" (average));

    red = average;
    asm ("" : "+r" (red));
    red *= red_gain;
    red >>= 8;
    if (red & 0xffe0)
        red = 31;

    green = average;
    green *= green_gain;
    green >>= 8;
    if (green & 0xffe0)
        green = 31;

    blue = average;
    blue *= blue_gain;
    blue >>= 8;
    if (blue & 0xffe0)
        blue = 31;

    return red | (green << 5) | (blue << 10);
}
