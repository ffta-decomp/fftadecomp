#define ADDRESS_0200F9E8 0x0200f9e8

typedef unsigned int u32;
struct ListOwner;
struct LinkedNode;
typedef u32 (*NodeVisitor)(struct LinkedNode *node, void *context);

struct RecordManager {
    unsigned char unknown_before_50[80];
    struct ListOwner *records;
};
extern void VisitRecordNodes(const struct ListOwner *, NodeVisitor, void *);
extern u32 QueryPendingRecordNode(struct LinkedNode *, void *);


/* This manager lives in ordinary RAM; the real visitor may set the local flag. */
u32 HasPendingRecord(void) __asm__("BattleStateDependency_000A9448");
u32 HasPendingRecord(void)
{
    struct RecordManager *manager = (struct RecordManager *)ADDRESS_0200F9E8;
    u32 found = 0;
    VisitRecordNodes(manager->records,
                     QueryPendingRecordNode, &found);
    return found;
}
