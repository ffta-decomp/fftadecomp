extern void RemoveCurrentGroupTaskSubtree(void *node);

void RemoveSceneTaskBranch(void *node)
{
    RemoveCurrentGroupTaskSubtree(node);
}
