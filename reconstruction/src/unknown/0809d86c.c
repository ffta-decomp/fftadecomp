#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"
typedef signed char s8;
struct DisplacementResult { u8 helper_header[8]; u16 value; u8 helper_body[90]; };
typedef void (*ClearAllocation)(void *, u32);
extern void *AllocateBattleResult(u32 bytes);
extern void InitializeDisplacementResult(struct DisplacementResult *, void *, s8);

/* Allocation/clear precede the halfword store and existing initializer. */
struct DisplacementResult *CreateBattleDisplacementResult(void *context,
    u8 direction, u16 value)
{
    struct DisplacementResult *result = AllocateBattleResult(100);
    (*(ClearAllocation *)ADDRESS_0836D4B8)(result, 100);
    result->value = value;
    InitializeDisplacementResult(result, context, (s8)direction);
    return result;
}
