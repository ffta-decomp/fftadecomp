struct TreeNode;
struct TreeContainer { void *pool; void *list; struct TreeNode *root; };
extern void DetachTreeNode(struct TreeContainer *container, struct TreeNode *node);
extern void ReleaseDetachedTreeNode(void *pool, void *node);

void DetachAndFreeTreeNode(struct TreeContainer *container, struct TreeNode *node)
{
    DetachTreeNode(container, node);
    ReleaseDetachedTreeNode(container->pool, node);
}
