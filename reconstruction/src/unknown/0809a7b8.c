#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned char u8;
typedef unsigned int u32;
struct Actor;
struct ListOwner;
struct LinkedNode;
struct ActorCountFilter { u8 count, filters; unsigned short reserved; };
struct ActorListContext { u8 unknown00[20]; struct ListOwner *actors; };
typedef u32 (*ActorCallback)(struct Actor *, struct ActorCountFilter *);
struct WordVisitor { struct ActorCountFilter *argument; ActorCallback callback; };
typedef u32 (*NodeVisitor)(struct LinkedNode *, const struct WordVisitor *);
typedef void (*ClearAllocation)(void *, u32);
extern void VisitActorNodes(const struct ListOwner *, NodeVisitor, struct WordVisitor *);
extern u32 VisitActorNodeWord(struct LinkedNode *, const struct WordVisitor *);
extern u32 CountEligibleActor(struct Actor *, struct ActorCountFilter *);

u8 CountContextEligibleActorsWithFlag13Filter(struct ActorListContext *context)
{
    struct ActorCountFilter counter;
    struct WordVisitor visitor;
    ActorCallback callback;
    (*(ClearAllocation *)ADDRESS_0836D4B8)(&counter, 4);
    counter.filters |= 1;
    callback = CountEligibleActor;
    visitor.argument = &counter;
    visitor.callback = callback;
    VisitActorNodes(context->actors, VisitActorNodeWord, &visitor);
    return counter.count;
}
