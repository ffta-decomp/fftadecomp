/* Upstream source: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b,
 * src/08147830.c. Algorithm and source phases retained; only project type
 * include and stable linkage adapted. External-game claims below are upstream
 * commentary, not a separately verified comparison in this delivery. */
#include "ffta/types.h"

enum {
    RGB5_RED_MASK = 0x1F,
    RGB5_GREEN_MASK = 0x3E0,
    RGB5_BLUE_MASK = 0x7C00,
    RGB5_CHANNEL_MAX = 31,
    RGB5_WEIGHT_ONE = 16,
};

u16 BlendSaturatedRgb5(u16, u16, u8, u8) asm("CoreLibrary42_00147830");

/* Complete [0x08147830, 0x081478DC): 172 bytes, 86 instructions. */
u16 BlendSaturatedRgb5(u16 color, u16 reference, u8 reference_weight, u8 color_weight)
{
    /* The channels are unsigned: every scale is muls then lsrs #4
       (0x08147880-0x081478A2), not the asrs of a signed quotient. */
    u32 reference_red;
    u32 reference_green;
    u32 reference_blue;
    u32 color_red;
    u32 color_green;
    u32 color_blue;
    u16 scaled_reference_red;
    u16 scaled_reference_green;
    u16 scaled_reference_blue;

    /* Green and blue are each masked, then shifted, as two statements: the
       ands/lsrs pairs at 0x0814785C, 0x08147866, 0x08147872 and 0x0814787A,
       in a frame that saves r8 and sb and reserves 4 bytes
       (0x08147832-0x08147838).  The function is byte for byte the palette
       library's copy in Tactics Ogre: The Knight of Lodis (totkol
       sub_08138B00); other functions of that shared library, such as
       src/081478DC.c, extract a channel in one expression. */
    reference_red = reference & RGB5_RED_MASK;
    reference_green = reference & RGB5_GREEN_MASK;
    reference_green >>= 5;
    reference_blue = reference & RGB5_BLUE_MASK;
    reference_blue >>= 10;
    color_red = color & RGB5_RED_MASK;
    color_green = color & RGB5_GREEN_MASK;
    color_green >>= 5;
    color_blue = color & RGB5_BLUE_MASK;
    color_blue >>= 10;

    scaled_reference_red = reference_red * reference_weight / RGB5_WEIGHT_ONE;
    scaled_reference_green = reference_green * reference_weight / RGB5_WEIGHT_ONE;
    scaled_reference_blue = reference_blue * reference_weight / RGB5_WEIGHT_ONE;
    color_red = color_red * color_weight / RGB5_WEIGHT_ONE;
    color_green = color_green * color_weight / RGB5_WEIGHT_ONE;
    color_blue = color_blue * color_weight / RGB5_WEIGHT_ONE;

    color_red += scaled_reference_red;
    color_green += scaled_reference_green;
    color_blue += scaled_reference_blue;
    if (color_red > RGB5_CHANNEL_MAX)
        color_red = RGB5_CHANNEL_MAX;
    if (color_green > RGB5_CHANNEL_MAX)
        color_green = RGB5_CHANNEL_MAX;
    if (color_blue > RGB5_CHANNEL_MAX)
        color_blue = RGB5_CHANNEL_MAX;
    return color_red | (color_green << 5) | (color_blue << 10);
}
