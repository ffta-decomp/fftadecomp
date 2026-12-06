typedef unsigned int u32;
struct ListNode;
extern u32 ReadNodeWord(const struct ListNode *);
extern void ReleaseNodePayload(void *, void *);
u32 ReleaseNodeAllocation(struct ListNode *node, void *pool)
{
    void *allocation = (void *)ReadNodeWord(node);
    if (allocation != 0)
        ReleaseNodePayload(pool, allocation);
    return 1;
}
