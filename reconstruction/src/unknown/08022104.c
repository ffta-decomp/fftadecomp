typedef unsigned int u32;
struct ListNode; struct ListOwner;
extern u32 ReadNodeWord(const struct ListNode *);
extern struct ListNode *FindMatchingNode(struct ListOwner *, u32);
extern void RemoveMatchingNode(struct ListOwner *, struct ListNode *);
u32 RemoveMatchingSecondaryNode(struct ListNode *node, struct ListOwner *owner)
{
    struct ListNode *match = FindMatchingNode(owner, ReadNodeWord(node));
    if (match != 0)
        RemoveMatchingNode(owner, match);
    return 1;
}
