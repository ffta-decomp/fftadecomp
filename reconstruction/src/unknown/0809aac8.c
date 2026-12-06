typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
struct Actor { void *unit; u32 record_word; };
struct ListOwner;
struct LinkedNode;
struct ActorListContext { u8 unknown00[16]; struct ListOwner *actors; };
struct ActorCollection { s32 count; struct Actor **next; };
typedef u32 (*ActorCallback)(struct Actor *, struct ActorCollection *);
struct WordVisitor { struct ActorCollection *argument; ActorCallback callback; };
typedef u32 (*NodeVisitor)(struct LinkedNode *, const struct WordVisitor *);
extern void VisitLinkedNodes(const struct ListOwner *, NodeVisitor, struct WordVisitor *);
extern u32 VisitListOwnerWord(struct LinkedNode *, const struct WordVisitor *);
extern u32 ContentAppendCallback(struct Actor *, struct ActorCollection *);
/* Thirteen pointers is the original stack extent, not a proven list maximum. */
void ClearCollectedBattleActorRecords(struct ActorListContext *context)
{
    struct Actor *actors[13];
    struct ActorCollection collection;
    struct WordVisitor visitor;
    ActorCallback callback;
    collection.count = 0;
    collection.next = actors;
    callback = ContentAppendCallback;
    visitor.argument = &collection;
    visitor.callback = callback;
    VisitLinkedNodes(context->actors, VisitListOwnerWord, &visitor);
    if (collection.count > 0) {
        u32 cleared_record = 0;
        struct Actor **cursor = actors;
        s32 remaining = collection.count;
        do {
            struct Actor *actor = *cursor++;
            actor->record_word = cleared_record;
        } while (--remaining != 0);
    }
}
