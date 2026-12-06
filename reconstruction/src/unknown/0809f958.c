typedef unsigned short u16;
typedef unsigned int u32;
extern const u16 gUnitStatusScaleByStep[];

u32 LookupUnitStatusScale(int step) __asm__("IsolatedCore57_0009F958");
u32 LookupUnitStatusScale(int step)
{
    return gUnitStatusScaleByStep[step];
}
