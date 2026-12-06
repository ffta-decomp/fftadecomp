#include "symbol-map/unknown_ewram.h"
void *GetManagedWorkAllocator(void) __asm__("CoreDependency29_0008F77C");
void *GetManagedWorkAllocator(void)
{
    return *(void **)data_0200F458;
}
