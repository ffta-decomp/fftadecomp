#define ADDRESS_0200F898 0x0200f898

typedef unsigned int u32;
extern u32 AdvanceCoordinateRecord(void *record);

u32 AdvanceGlobalCoordinateRecord(void) __asm__("CoreDependency29_000A83DC");
u32 AdvanceGlobalCoordinateRecord(void)
{
    return AdvanceCoordinateRecord((void *)ADDRESS_0200F898);
}
