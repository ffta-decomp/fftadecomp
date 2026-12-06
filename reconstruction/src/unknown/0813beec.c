#define ADDRESS_089569F8 0x089569f8
#define ADDRESS_0200F3B4 0x0200f3b4
#define ADDRESS_089564FC 0x089564fc
#define ADDRESS_0836D4BC 0x0836d4bc
#define ADDRESS_03003860 0x03003860
#define ADDRESS_089569AC 0x089569ac
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
extern void RetailCall_0814186c(const volatile void *source, void *destination, u32 control);
extern void RetailCall_08135fa0(const void *source, void *destination, u16 count, u8 width, u16 value);
typedef void (*Callback)(void *destination, const void *source, u32 count);
void CoreGlobal36_0013BEEC(void)
{
    volatile u16 zero;
    u8 **buffer;
    RetailCall_0814186c((void *)ADDRESS_089569F8, (void *)0x06000000, 0x4d6);
    zero = 0;
    buffer = (u8 **)ADDRESS_0200F3B4;
    RetailCall_0814186c(&zero, *buffer + 2, 0x01000400);
    RetailCall_08135fa0((void *)ADDRESS_089564FC, *buffer + 2, 600, 30, 0);
    (*(Callback *)ADDRESS_0836D4BC)((void *)ADDRESS_03003860, (void *)ADDRESS_089569AC, 32);
}
