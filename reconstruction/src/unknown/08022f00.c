#define ADDRESS_0200F3D4 0x0200f3d4
#define ADDRESS_0836D4B8 0x0836d4b8
#define ADDRESS_03003860 0x03003860
#define ADDRESS_0200F390 0x0200f390
/* Scale the two original RGB555 palette banks during the retained transition.
 * The curve has 22 active bytes and 24 bytes of target ABI storage; the runtime
 * palette pointer is asserted at +92. Empty operands preserve initialized
 * argument, address, mask and product phases and emit no instructions.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct TransitionState {
    u16 first, second, target_first, target_second;
    u16 step_first, step_second;
    s16 delta_first, delta_second, error, half_second, remaining;
};
struct PaletteRuntime {
    u8 unknown_00[13];
    u8 mode_counter;
    u8 unknown_0e[54];
    struct TransitionState curve;
    const u16 *palette;
};
typedef char PalettePointerAt92[((u32)&((struct PaletteRuntime *)0)->palette) == 92 ? 1 : -1];
typedef void (*PaletteCallback)(u16 *, u32);
extern void RetailCall_080076f4(struct TransitionState *);
extern u32 RetailCall_08007894(const struct TransitionState *);
extern s32 RetailCall_08007a60(u32);
extern void RetailCall_0801db3c(void);
extern void RetailCall_0801db78(void);
extern void RetailCall_08022e58(void);
extern void RetailCall_0814224c(u16 *, u32, PaletteCallback);
extern s32 RetailCall_081426b8(s32, s32);

static inline u16 ScalePaletteColor(u16 color, s32 scale, u32 red_mask, u32 component_mask)
{
    s32 component;
    register u32 red_field asm("r0") = red_mask;
    register s32 red_product asm("r2");
    u32 packed;
    u32 shifted_color;
    asm("" : "+r"(red_field));
    red_field &= color;
    red_product = (s32)red_field * scale;
    asm("" : "+r"(red_product));
    packed = (u32)(red_product >> 5);
    shifted_color = (u32)color << 16;
    component = ((shifted_color >> 21) & component_mask) * scale;
    packed |= (u32)(component >> 5) << 5;
    component = ((shifted_color >> 26) & component_mask) * scale;
    packed |= (u32)(component >> 5) << 10;
    return packed;
}

u32 CoreGlobal36_00022F00(u8 mode)
{
    register struct TransitionState *curve asm("r5") =
        (struct TransitionState *)ADDRESS_0200F3D4;
    const u16 *first;
    const u16 *second;
    u16 *first_output;
    register u16 *second_output asm("r8");
    register u32 second_output_address asm("r2");
    register u32 bank_bytes asm("r0");
    u16 distance;
    s32 sample;
    s32 scale;
    int remaining;
    register u32 red_mask asm("r9");
    u32 component_mask;
    asm("" : "+r"(curve));
    switch (mode) {
    case 15: {
        struct PaletteRuntime *owner =
            (struct PaletteRuntime *)((u8 *)curve - 68);
        --owner->mode_counter;
        if (owner->mode_counter == 255)
            RetailCall_0801db3c();
        if (RetailCall_08007894(curve) != 0) {
            RetailCall_08022e58();
            return 1;
        }
        break;
    }
    case 16: {
        struct PaletteRuntime *owner =
            (struct PaletteRuntime *)((u8 *)curve - 68);
        --owner->mode_counter;
        if (owner->mode_counter == 255)
            RetailCall_0801db78();
        if (RetailCall_08007894(curve) != 0) {
            register PaletteCallback *callback_slot asm("r2") =
                (PaletteCallback *)ADDRESS_0836D4B8;
            register u16 *callback_buffer asm("r0") = (u16 *)ADDRESS_03003860;
            register u32 callback_bytes asm("r1") = 1024;
            asm("" : "+r"(callback_slot), "+r"(callback_buffer),
                "+r"(callback_bytes));
            RetailCall_0814224c(callback_buffer, callback_bytes, *callback_slot);
            return 1;
        }
        break;
    }
    }
    RetailCall_080076f4(curve);
    first = ((struct PaletteRuntime *)ADDRESS_0200F390)->palette;
    bank_bytes = 512;
    asm("" : "+r"(bank_bytes));
    second = (const u16 *)((u32)first + bank_bytes);
    first_output = (u16 *)ADDRESS_03003860;
    second_output_address = bank_bytes;
    asm("" : "+r"(second_output_address));
    second_output_address += (u32)first_output;
    asm("" : "+r"(second_output_address));
    second_output = (u16 *)second_output_address;
    asm("" : "+r"(second_output));
    sample = RetailCall_081426b8(64, (s16)curve->target_second);
    sample *= (s16)curve->first;
    sample = (s16)RetailCall_08007a60((u8)sample);
    distance = 32 - (sample >> 3);
    remaining = 255;
    component_mask = 31;
    asm("" : "+r"(component_mask));
    red_mask = 31;
    asm("" : "+r"(red_mask));
    scale = 32 - distance;
    do {
        *first_output++ = ScalePaletteColor(*first, scale, red_mask, component_mask);
        *second_output = ScalePaletteColor(*second, scale, red_mask, component_mask);
        {
            register u32 output_step asm("r2") = 2;
            asm("" : "+r"(output_step));
            second_output = (u16 *)((u32)second_output + output_step);
        }
        --remaining;
        ++first;
        ++second;
    } while (remaining >= 0);
    return 0;
}
