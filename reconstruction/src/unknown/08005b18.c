struct TaskNode;
struct TaskGroupRootView { void *allocator; struct TaskNode *first_root; };
extern void RemoveTaskSubtree(struct TaskGroupRootView *group, struct TaskNode *root);

void RemoveFirstTaskRoot(struct TaskGroupRootView *group)
    __asm__("SceneActionDependency_00005B18");
void RemoveFirstTaskRoot(struct TaskGroupRootView *group)
{
    if (group->first_root != 0)
        RemoveTaskSubtree(group, group->first_root);
}
