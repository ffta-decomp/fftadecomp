typedef unsigned char u8;
typedef unsigned int u32;
extern u8 *gNativeDialogContext;
extern u32 UpdateNativeDialogControl(void *) asm("RetailCall_08017180");
u32 UpdateNativeDialogResourceClose(void) asm("Buffer55_00018A90");
u32 UpdateNativeDialogResourceClose(void)
{
    return (u8)UpdateNativeDialogControl(gNativeDialogContext+20);
}
