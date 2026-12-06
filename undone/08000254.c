typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define WORD(address) (*(volatile u32 *)(address))
#define HALF(address) (*(volatile u16 *)(address))
#define BYTE(address) (*(volatile u8 *)(address))

extern void RetailCall_08000460(void);
extern void RetailCall_0800052c(void);
extern void RetailCall_0800058c(void);
extern void RetailCall_080005cc(void);
extern void RetailCall_08000670(void);
extern void RetailCall_08000a48(void);
extern void RetailCall_0800105c(void);
extern void RetailCall_08002710(void);
extern void RetailCall_0800323c(void);
extern void RetailCall_080032b0(void);
extern void RetailCall_0800337c(void);
extern void RetailCall_08003f10(void);
extern void RetailCall_0800977c(void);
extern void RetailCall_081414bc(void);
extern void RetailCall_08141884(u32 discard, u32 flags);
extern u32 RetailCall_08141d9c(void);
extern void RetailCall_081479dc(void);


struct IrqCodeWords { u32 words[15]; };

/* Original copy sites independently establish each base, then use its word offset. */
#define COPY_IRQ_WORD(index) do { \
    register volatile struct IrqCodeWords *destination asm("r0") = \
        (volatile struct IrqCodeWords *)0x030008d0; \
    register const struct IrqCodeWords *source asm("r1") = \
        (const struct IrqCodeWords *)0x0814942c; \
    asm("" : "+r"(destination), "+r"(source)); \
    destination->words[index] = source->words[index]; \
} while (0)

void Startup59_00000254(void)
{
    HALF(0x04000204) = 0x45b6;
    HALF(0x03000e50) = 0;
    (void)HALF(0x03000ea6);
    HALF(0x03000ea6) = 0;
    RetailCall_0800337c();
    RetailCall_08002710();
    WORD(0x040000b8) = 0;
    WORD(0x040000c4) = 0;
    WORD(0x040000d0) = 0;
    WORD(0x040000dc) = 0;
    RetailCall_08000a48();
    RetailCall_0800105c();
    RetailCall_081414bc();
    RetailCall_081479dc();
    RetailCall_080032b0();
    RetailCall_0800323c();
    RetailCall_0800058c();
    COPY_IRQ_WORD(0);
    COPY_IRQ_WORD(1);
    COPY_IRQ_WORD(2);
    COPY_IRQ_WORD(3);
    COPY_IRQ_WORD(4);
    COPY_IRQ_WORD(5);
    COPY_IRQ_WORD(6);
    COPY_IRQ_WORD(7);
    COPY_IRQ_WORD(8);
    COPY_IRQ_WORD(9);
    COPY_IRQ_WORD(10);
    COPY_IRQ_WORD(11);
    COPY_IRQ_WORD(12);
    COPY_IRQ_WORD(13);
    COPY_IRQ_WORD(14);
    WORD(0x03007ffc) = WORD(0x03000ee0);
    RetailCall_08000670();
    (void)BYTE(0x03000ed5);
    BYTE(0x03000ed5) = 1;
    if ((u16)RetailCall_08141d9c() != 0)
        WORD(0x0200f370) = 0;
    RetailCall_0800977c();
    RetailCall_0800052c();
    RetailCall_080005cc();

    for (;;) {
        if (BYTE(0x030028a9) != 0) {
            if ((WORD(0x03000e58) & 0x100) != 0 &&
                (WORD(0x03000e58) & 0x80) == 0) {
                RetailCall_08141884(1, 128);
            } else {
                while (HALF(0x03000e10) == 0) {
                }
            }
            (void)HALF(0x03000e10);
            HALF(0x03000e10) = 0;
            RetailCall_08003f10();
            RetailCall_08000460();
        } else {
            (void)HALF(0x03000e10);
            HALF(0x03000e10) = 0;
            while (HALF(0x03000e10) == 0) {
            }
            RetailCall_08000460();
        }
    }
}
