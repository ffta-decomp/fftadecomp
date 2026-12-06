#include "engine/tasks/task_tree.h"

extern void *GetTaskPayload(TaskNode *node) __asm__("SceneHelper_08005BFC");
extern u32 ReadDefinitionObjectDataWord(const void *object);


u32 RemainingBand43_000DABB4(TaskNode *node)
{
    const u32 *payload = (const u32 *)GetTaskPayload(node);
    return ReadDefinitionObjectDataWord((const void *)payload[1]);
}
