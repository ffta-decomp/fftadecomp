/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct TaskStateView { u32 unknown00; u8 mode; };
extern u32 GetGameFlag(u16);
extern struct TaskStateView *gStatePointer_0200F438;

u32 IsBattleMode4WithOnlyFlag3(void)
{
    struct TaskStateView **root=&gStatePointer_0200F438;
    if ((*root)->mode==4 && (u8)GetGameFlag(3) && !(u8)GetGameFlag(4))
        return 1;
    return 0;
}
