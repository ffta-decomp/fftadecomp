#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"
struct Container;
struct Owner { void *pool; struct Container *groups, *scratch; u16 lower, upper, alternate_lower, alternate_upper; u8 unknown20[460]; u16 flags; u8 unknown482[6]; };
typedef char OwnerSize488[sizeof(struct Owner) == 488 ? 1 : -1];
typedef char FlagsAt480[(u32)&((struct Owner *)0)->flags == 480 ? 1 : -1];
typedef void (*MemoryClear)(void *, u32);
extern void *AllocateOwnerMemory(void *, u32);
extern struct Container *CreateOwnerContainer(void *);

struct Owner *CreateBattleRecordOwner(void *pool, u16 lower, u16 upper, u16 alternate_lower, u16 alternate_upper)
{
    struct Owner *owner = AllocateOwnerMemory(pool, sizeof(struct Owner));
    (*(const MemoryClear *)ADDRESS_0836D4B8)(owner, sizeof(struct Owner));
    owner->pool = pool;
    owner->groups = CreateOwnerContainer(pool);
    owner->scratch = CreateOwnerContainer(owner->pool);
    owner->lower = lower;
    owner->upper = upper;
    owner->alternate_lower = alternate_lower;
    owner->alternate_upper = alternate_upper;
    owner->flags = 3;
    return owner;
}
