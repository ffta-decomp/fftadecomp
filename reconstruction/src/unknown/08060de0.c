typedef unsigned char u8;
typedef unsigned int u32;
extern u8 *gMenuInteractionContext;


u32 ReadMenuInteractionSelector(void) __asm__("CoreFrontier_00060DE0");
u32 ReadMenuInteractionSelector(void)
{
    return gMenuInteractionContext[23];
}
