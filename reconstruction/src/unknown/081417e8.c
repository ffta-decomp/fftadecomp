#define ADDRESS_020084D4 0x020084d4
extern unsigned char RetailCall_0814180c(void);

unsigned short CoreDependency29_001417E8(void)
{
    unsigned short result;
    if (RetailCall_0814180c())
        result = *(unsigned short *)ADDRESS_020084D4;
    else
        result = 0xffff;
    return result;
}
