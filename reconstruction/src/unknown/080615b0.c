#define ADDRESS_08061189 0x08061189u
#define ADDRESS_0806119D 0x0806119Du

typedef unsigned int u32;

extern void SetSceneCallbacks(u32 first, u32 second);


void CoreRegion30_000615B0(void)
{
    SetSceneCallbacks(ADDRESS_08061189, ADDRESS_0806119D);
}
