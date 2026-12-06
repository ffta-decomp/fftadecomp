#include "ffta/unsigned_types.h"
extern const u8 * const NativeReferenceTextTable[];
extern u32 CopyNativeEncodedText(u8 *,const u8 *) asm("RetailCall_08018C24");
u16 ExpandNativeReferenceTextToken(u8 *,u8) asm("CoreFrontier_0001624C");
u16 ExpandNativeReferenceTextToken(u8 *destination, u8 selector)
{
    return CopyNativeEncodedText(destination, NativeReferenceTextTable[selector]);
}
