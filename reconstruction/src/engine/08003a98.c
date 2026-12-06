#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08003A98.c; SHA256 0c778120e7bc93a1c58464540aad7c41ddec4d5968b8e45752b486955b35a03d; original notices retained. */

// Complete target [0x08003A98, 0x08003B1C): 132 bytes, 47 instructions.
// 70b5464640b482b0164b1a8800251d80154e164ce08880210843002188462843
// e0803080124908801a80424600921149114c6846221c3df1cdfe4046019001a8
// 0e49221c3df1c6fe0d4801214172922252008018017002b008bc984670bc01bc
// 0047000008020004500e0003a00e000300020004700800030100000580270003
// a0280003
// Enables interrupt bit 7 (serial) with IME held off, then clears two
// words and arms the serial state at 0x030028A0.

typedef struct {
    u8 unknown_000[9];
    u8 field_09;
    u8 unknown_00A[0x11A];
    u8 ready;
} SerialInterruptArmState;

typedef struct {
    u8 unknown_00[6];
    u16 interrupt_mask;
} InterruptMaskView;

extern SerialInterruptArmState SerialLinkState __asm__("data_030028A0");
extern InterruptMaskView InterruptMaskState __asm__("data_03000EA0");
extern u16 InterruptEnableShadow __asm__("data_03000E50");
extern u32 data_03000870;
extern u32 data_03002780;
extern void BiosCpuSet(const void *source, void *destination, u32 control)
    __asm__("func_0814186C");

void EnableSerialInterruptAndArmState(void) __asm__("func_08003A98");

void EnableSerialInterruptAndArmState(void)
{
    u32 fill_first;
    u32 fill_second;
    u16 ime;
    u16 *shadow;

    // plausible: REG_IME is hardware; the saved value is read from the register.
    ime = *(volatile u16 *)0x04000208;
    // plausible: REG_IME is hardware; the zero store must reach the register.
    *(volatile u16 *)0x04000208 = 0;
    // The ROM takes the shadow's address (ldr r6, =0x03000E50 at 0x08003AA8)
    // before the mask update at 0x08003AAA and holds it in r6 to the store at
    // 0x08003ABA, as src/08003888.c takes its pointers before its stores.
    shadow = &InterruptEnableShadow;
    InterruptMaskState.interrupt_mask |= 0x80;
    *shadow = InterruptMaskState.interrupt_mask;
    *(u16 *)0x04000200 = *shadow;
    // plausible: REG_IME is hardware; restoring it re-enables interrupts.
    *(volatile u16 *)0x04000208 = ime;

    fill_first = 0;
    BiosCpuSet(&fill_first, &data_03000870, 0x05000001);
    fill_second = 0;
    BiosCpuSet(&fill_second, &data_03002780, 0x05000001);
    SerialLinkState.field_09 = 1;
    SerialLinkState.ready = 1;
}
