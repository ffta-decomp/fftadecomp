struct TaskGroup;
struct TaskNode;
struct SceneRoot { struct TaskGroup *group; };
extern struct SceneRoot *gSceneRoot;
extern void RemoveTaskSubtree(struct TaskGroup *,struct TaskNode *);
void CoreRegion_00121BB8(struct TaskNode *node)
{
 RemoveTaskSubtree(gSceneRoot->group,node);
}
