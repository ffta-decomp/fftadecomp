typedef unsigned char u8;
typedef unsigned int u32;
extern u8 *gNativeDialogContext;
extern u32 UpdateNativeDialogControl(void *) asm("RetailCall_080172f0");
u32 UpdateNativeDialogSimpleClose(void) asm("Buffer55_00018A0C");
u32 UpdateNativeDialogSimpleClose(void)
{
    return (u8)UpdateNativeDialogControl(gNativeDialogContext+20);
}
