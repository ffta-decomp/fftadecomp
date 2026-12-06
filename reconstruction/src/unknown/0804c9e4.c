#define ADDRESS_0201F540 0x0201F540
#define ADDRESS_03002710 0x03002710

typedef unsigned short u16;
typedef unsigned int u32;
extern void RunTaskGroup(void *group, u32 count) __asm__("RunTaskGroup");

/* Advance this native menu group before observing its current state. */
u32 CoreRegion_0004C9E4(void)
{
    RunTaskGroup((void *)ADDRESS_03002710, 5);
    return **(u16 **)ADDRESS_0201F540;
}
