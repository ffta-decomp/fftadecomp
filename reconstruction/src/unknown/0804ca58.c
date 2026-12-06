typedef unsigned int u32;

extern unsigned char *data_0201F53C;

extern void *Allocate_08007138(void *storage, u32 byte_count) asm("Allocate_08007138");

void *CoreRegion_0004CA58(u32 byte_count)
{
    register u32 count_in_r1 asm("r1") = byte_count;
    return Allocate_08007138(*(void **)(&data_0201F53C), count_in_r1);
}
