typedef unsigned short u16;

extern u16 data_02007F10;

/* The global state's wider meaning is unknown; preserve the low-halfword wrap. */
u16 ReadGlobalStateSuccessor(void) __asm__("CoreGlobal36_0001AE00");
u16 ReadGlobalStateSuccessor(void)
{
    return (u16)(*(u16 *)(&data_02007F10) + 1);
}
