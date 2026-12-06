struct TaskGroupPoolView { void *pool; };
extern void ReleasePoolAllocation(void *pool, void *allocation);
extern void ClearFirstWord(void *address);

void ReleaseTaskGroupStorage(struct TaskGroupPoolView *group)
    __asm__("SceneActionDependency_00005C34");
void ReleaseTaskGroupStorage(struct TaskGroupPoolView *group)
{
    void *pool = group->pool;
    ReleasePoolAllocation(pool, group);
    /* The original clears the retained allocator, after freeing the group. */
    ClearFirstWord(pool);
}
