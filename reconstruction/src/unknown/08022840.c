#define ADDRESS_0200F434 0x0200f434

typedef unsigned int u32;
extern void *AllocatePoolBytes(void *pool, u32 byte_count);
void *AllocateGlobalPoolBytes(u32 byte_count)
{
    return AllocatePoolBytes(*(void **)ADDRESS_0200F434, byte_count);
}
