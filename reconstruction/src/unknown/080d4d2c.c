#include "engine/tasks/task_tree.h"

typedef signed char s8;
typedef signed short s16;

extern u32 IsDefinitionResourceStateOne(const void *);
extern void UnlinkDefinitionResource(void *);
extern void ReleaseDefinitionResourceGroup(u8);
void *PollAndReleaseDefinitionResource(void *handle, u8 group)
{
    if (handle != 0 && IsDefinitionResourceStateOne(handle) != 0) {
        UnlinkDefinitionResource(handle);
        ReleaseDefinitionResourceGroup(group);
        return 0;
    }
    return handle;
}
