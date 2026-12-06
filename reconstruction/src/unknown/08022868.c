#define ADDRESS_0200F434 0x0200f434
/* Actual shared pool cell consumed by the candidate-container allocator. */
void *GetSharedAllocationPool(void)
{
    return *(void * const *)ADDRESS_0200F434;
}
