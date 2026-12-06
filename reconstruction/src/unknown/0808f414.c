typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct ProjectedRect {
    s32 minX;
    s32 maxX;
    s32 minY;
    s32 maxY;
} ProjectedRect;

typedef struct SceneNode SceneNode;
struct SceneNode {
    u16 flags;
    u8 unknown02[4];
    s16 x, height, y;
    u8 unknown0C[8];
    u8 modeA, modeB;
    u8 unknown16[24];
    u8 queryResults[16];
    u8 rectCount;
    u8 unknown3F;
    ProjectedRect rectangles[16];
    ProjectedRect bounds;
    const void *handle;
    const void *cachedDescriptor;
    const void *requestedDescriptor;
    SceneNode *child, *sibling, *parent;
    SceneNode *outputNext;
};
typedef char SceneNodeLayoutCheck[sizeof(SceneNode) == 364 ? 1 : -1];

#define NODE_OFFSET(field) ((u32)&((SceneNode *)0)->field)
#define KEEP_LOW(value) __asm__("" : "+l"(value))

#define MERGE_RECT_EDGE(output, input, member, ordering)                            \
    do {                                                                             \
        register s32 currentEdge __asm__("r1") = (output)->member;                    \
        register s32 incomingEdge __asm__("r0");                                      \
        KEEP_LOW(currentEdge);                                                       \
        incomingEdge = (input)->member;                                              \
        KEEP_LOW(incomingEdge);                                                      \
        if (currentEdge ordering incomingEdge)                                        \
            (output)->member = incomingEdge;                                         \
    } while (0)

typedef struct SceneWalkLocals {
    s16 xOffset, yOffset;
    s16 projectedX, projectedY, projectedDepth;
    u16 alignment;
    SceneNode *volatile tail;
    SceneNode *volatile root;
    volatile u32 rebuiltCount;
} SceneWalkLocals;
typedef char SceneWalkLayoutCheck[sizeof(SceneWalkLocals) == 24 ? 1 : -1];

typedef u32 (*SceneRectProjector)(const void *, s32, s32, u8, u8, ProjectedRect *);
extern SceneRectProjector sceneRectProjector;
extern const void *ReadSceneHandle(const void *handle);
extern void ReadSceneOffsets(const void *object, s16 *x, s16 *y);
extern void QuerySceneDescriptors(s16 x, s16 height, s16 y, s16 xOffset, s16 yOffset,
                                  const void *descriptor, u8 *out, u8 modeA, u8 modeB);
extern void ProjectSceneCoordinates(s16 x, s16 height, s16 y,
                                    s16 *outX, s16 *outY, s16 *outDepth);

void GatherProjectedSceneNodes(SceneNode *root, SceneNode **head)
    __asm__("CoreFrontier_0008F414");
void GatherProjectedSceneNodes(SceneNode *root, SceneNode **head)
{
    SceneWalkLocals locals;
    SceneNode *node = root;
    register SceneNode **retainedHead __asm__("sl");
    SceneNode *previous;

    KEEP_LOW(node);
    retainedHead = head;
    __asm__("" : "+r"(retainedHead));
    locals.rebuiltCount = 0;
    previous = (SceneNode *)-1;
    locals.root = node;
    {
        register SceneNode *initialTail __asm__("r1") = 0;

        __asm__("" : "+l"(initialTail));
        locals.tail = initialTail;
    }

walk:
    if (node != 0) {
        register SceneNode *child __asm__("r1");
        u16 flags;

        {
            register u32 childOffset __asm__("r3") = NODE_OFFSET(child);

            register SceneNode **childSlot __asm__("r0");

            KEEP_LOW(childOffset);
            childSlot = (SceneNode **)((u8 *)node + childOffset);
            KEEP_LOW(childSlot);
            child = *childSlot;
            KEEP_LOW(child);
        }
        if (child != 0 && child != previous) {
            register u32 siblingOffset __asm__("r4") = NODE_OFFSET(sibling);

            register SceneNode **siblingSlot __asm__("r0");

            KEEP_LOW(siblingOffset);
            siblingSlot = (SceneNode **)((u8 *)node + siblingOffset);
            KEEP_LOW(siblingSlot);
            if (*siblingSlot == previous)
                goto backtrack;
            previous = node;
            node = child;
            goto walk;
        }
        {
            register u32 siblingOffset __asm__("r5") = NODE_OFFSET(sibling);

            register SceneNode **siblingSlot __asm__("r0");

            KEEP_LOW(siblingOffset);
            siblingSlot = (SceneNode **)((u8 *)node + siblingOffset);
            KEEP_LOW(siblingSlot);
            if (*siblingSlot == previous)
                goto backtrack;
        }
        {
            register u32 cachedOffset __asm__("r6") = NODE_OFFSET(cachedDescriptor);

            register const void **firstSlot __asm__("r0");
            register const void **wantedSlot __asm__("r1");
            register u32 wantedOffset __asm__("r2");
            register const void *current __asm__("r2");
            register const void *wanted __asm__("r0");

            KEEP_LOW(cachedOffset);
            firstSlot = (const void **)((u8 *)node + cachedOffset);
            KEEP_LOW(firstSlot);
            wantedOffset = NODE_OFFSET(requestedDescriptor);
            KEEP_LOW(wantedOffset);
            wantedSlot = (const void **)((u8 *)node + wantedOffset);
            KEEP_LOW(wantedSlot);
            current = *firstSlot;
            KEEP_LOW(current);
            wanted = *wantedSlot;
            KEEP_LOW(wanted);
            if (current != wanted)
                goto rebuild;
        }
        flags = node->flags;
        if ((flags & 33) == 1) {
            register u32 rawCount __asm__("r3") = locals.rebuiltCount;

            register s32 signedCount __asm__("r0");

            KEEP_LOW(rawCount);
            signedCount = (s16)rawCount;
            KEEP_LOW(signedCount);
            if (signedCount > 1) {
                goto append;
            } else {
                register u32 activeBit __asm__("r0") = 2;
                register u32 flagBits __asm__("r1") = flags;

                __asm__("" : "+l"(activeBit), "+l"(flagBits));
                activeBit &= flagBits;
                KEEP_LOW(activeBit);
                if (activeBit != 0)
                    goto append;
            }
        }

rebuild:
        {
            register u32 cacheAddress __asm__("r4") =
                (u32)&((SceneNode *)0)->cachedDescriptor;
            register const void **cachedSlot __asm__("r9");
            register u32 requestOffset __asm__("r5");
            register const void *requested __asm__("r0");
            const void **writeSlot;

            __asm__("" : "+l"(cacheAddress));
            cacheAddress += (u32)node;
            __asm__("" : "+l"(cacheAddress));
            writeSlot = (const void **)cacheAddress;
            cachedSlot = writeSlot;
            __asm__("" : "+r"(cachedSlot));
            requestOffset = NODE_OFFSET(requestedDescriptor);
            KEEP_LOW(requestOffset);
            {
                register const void **requestedSlot __asm__("r0");

                requestedSlot = (const void **)((u8 *)node + requestOffset);
                KEEP_LOW(requestedSlot);
                requested = *requestedSlot;
            }
            __asm__("" : "+l"(requested));
            *writeSlot = requested;
            if (requested != 0) {
                ProjectedRect *sample;
                ProjectedRect *bounds;
                register u32 boundsOffset __asm__("r6");
                s32 ordinal;
                u32 countBeforeMerge;
                register u8 *countSlot __asm__("r2");
                register s32 firstCount __asm__("r3");
                register s32 nextCount __asm__("r1");
                u32 projectedCount;
                register s16 *yOffsetOut __asm__("r8");
                register s16 *initialYOut __asm__("r6");
                register u32 initialOffset __asm__("r0");
                register s16 *projectionXOut __asm__("r4");
                register s16 *projectionYOut __asm__("r5");
                register s32 xInput __asm__("r0");
                register s32 heightInput __asm__("r1");
                register s32 yInput __asm__("r2");

                initialOffset = 0;
                /* The original resets the dead saved r4 before the first write. */
                __asm__ volatile("movs r4, #0" : "+l"(initialOffset) : : "r4", "cc");
                {
                    register s16 *initialXOut __asm__("r1") = &locals.xOffset;

                    /* This independent OUT is the address of the first store. */
                    __asm__("" : "+l"(initialXOut));
                    *initialXOut = initialOffset;
                }
                {
                    enum { OUTGOING_ARGUMENT_BYTES = 20 };
                    register u32 ySlotOffset __asm__("r6") =
                        OUTGOING_ARGUMENT_BYTES + (u32)&((SceneWalkLocals *)0)->yOffset;

                    /* Fixed 44-byte frame: this high add reads SP without changing it. */
                    __asm__("add %0, sp" : "+l"(ySlotOffset));
                    initialYOut = (s16 *)ySlotOffset;
                    __asm__("" : "+l"(initialYOut));
                }
                yOffsetOut = initialYOut;
                __asm__("" : "+r"(yOffsetOut));
                *initialYOut = initialOffset;
                if (node->handle != 0)
                    ReadSceneOffsets(ReadSceneHandle(node->handle), &locals.xOffset, yOffsetOut);
                QuerySceneDescriptors(node->x, node->height, node->y, locals.xOffset,
                    ({
                        register s16 *offsetAddress __asm__("r6") = yOffsetOut;

                        KEEP_LOW(offsetAddress);
                        *offsetAddress;
                    }), ({
                        register const void **descriptorAddress __asm__("r6") = cachedSlot;

                        KEEP_LOW(descriptorAddress);
                        *descriptorAddress;
                    }), node->queryResults, node->modeA, node->modeB);
                {
                    register u32 flagBits __asm__("r0") = node->flags;
                    register u32 setBits __asm__("r1");

                    KEEP_LOW(flagBits);
                    setBits = 3;
                    KEEP_LOW(setBits);
                    flagBits |= setBits;
                    KEEP_LOW(flagBits);
                    node->flags = flagBits;
                }
                xInput = node->x;
                heightInput = node->height;
                yInput = node->y;
                projectionXOut = &locals.projectedX;
                projectionYOut = &locals.projectedY;
                __asm__("" : "+l"(projectionXOut), "+l"(projectionYOut)
                           : "l"(xInput), "l"(heightInput), "l"(yInput));
                ProjectSceneCoordinates(xInput, heightInput, yInput,
                                        projectionXOut, projectionYOut, &locals.projectedDepth);
                {
                    register SceneRectProjector *projectorSlot __asm__("r6") = &sceneRectProjector;
                    register const void **descriptorSlot __asm__("r1");
                    register const void *descriptor __asm__("r0");
                    register s32 screenX __asm__("r1");
                    register s32 offsetX __asm__("r2");
                    register s32 screenY __asm__("r2");
                    register s16 *offsetYSlot __asm__("r5");
                    register s32 offsetY __asm__("r3");

                    KEEP_LOW(projectorSlot);
                    descriptorSlot = cachedSlot;
                    KEEP_LOW(descriptorSlot);
                    descriptor = *descriptorSlot;
                    KEEP_LOW(descriptor);
                    screenX = *projectionXOut;
                    KEEP_LOW(screenX);
                    offsetX = locals.xOffset;
                    KEEP_LOW(offsetX);
                    screenX += offsetX;
                    KEEP_LOW(screenX);
                    screenY = *projectionYOut;
                    KEEP_LOW(screenY);
                    offsetYSlot = yOffsetOut;
                    KEEP_LOW(offsetYSlot);
                    offsetY = *offsetYSlot;
                    KEEP_LOW(offsetY);
                    screenY += offsetY;
                    KEEP_LOW(screenY);
                    projectedCount = (*projectorSlot)(descriptor, screenX, screenY, node->modeA,
                                                     node->modeB, node->rectangles);
                }
                countSlot = &node->rectCount;
                KEEP_LOW(countSlot);
                *countSlot = projectedCount;
                sample = node->rectangles;
                boundsOffset = (u32)&((SceneNode *)0)->bounds;
                __asm__("" : "+l"(boundsOffset));
                bounds = (ProjectedRect *)((u8 *)node + boundsOffset);
                bounds->minY = sample->minY;
                bounds->maxY = sample->maxY;
                bounds->minX = sample->minX;
                bounds->maxX = sample->maxX;
                sample++;
                ordinal = 1;
                {
                    register u32 countAtMerge __asm__("r1") = locals.rebuiltCount;

                    KEEP_LOW(countAtMerge);
                    countAtMerge <<= 16;
                    KEEP_LOW(countAtMerge);
                    countBeforeMerge = countAtMerge;
                }
                firstCount = *(volatile u8 *)countSlot;
                KEEP_LOW(firstCount);
                if (ordinal < firstCount) {
                    ProjectedRect *firstLane;

                    __asm__("" : "+l"(boundsOffset));
                    firstLane = (ProjectedRect *)((u8 *)node + boundsOffset);
                    do {
                        register ProjectedRect *mergeBounds __asm__("r3");

                        MERGE_RECT_EDGE(firstLane, sample, minY, >=);
                        KEEP_LOW(boundsOffset);
                        mergeBounds = (ProjectedRect *)((u8 *)node + boundsOffset);
                        KEEP_LOW(mergeBounds);
                        MERGE_RECT_EDGE(mergeBounds, sample, minX, >=);
                        KEEP_LOW(boundsOffset);
                        mergeBounds = (ProjectedRect *)((u8 *)node + boundsOffset);
                        KEEP_LOW(mergeBounds);
                        MERGE_RECT_EDGE(mergeBounds, sample, maxY, <=);
                        KEEP_LOW(boundsOffset);
                        mergeBounds = (ProjectedRect *)((u8 *)node + boundsOffset);
                        KEEP_LOW(mergeBounds);
                        MERGE_RECT_EDGE(mergeBounds, sample, maxX, <=);
                        {
                            register s32 nextOrdinalStep __asm__("r0") = 1;

                            KEEP_LOW(nextOrdinalStep);
                            ordinal += nextOrdinalStep;
                        }
                        sample++;
                        nextCount = *(volatile u8 *)countSlot;
                        KEEP_LOW(nextCount);
                    } while (ordinal < nextCount);
                }
                {
                    register u32 flagBits __asm__("r0") = node->flags;
                    register u32 clearBits __asm__("r2") = 0xFFDF;
                    register u32 clearMask __asm__("r1");

                    __asm__("" : "+l"(flagBits), "+l"(clearBits));
                    clearMask = clearBits;
                    __asm__("" : "+l"(clearMask));
                    flagBits &= clearMask;
                    __asm__("" : "+l"(flagBits));
                    node->flags = flagBits;
                }
                locals.rebuiltCount = (countBeforeMerge + 0x10000u) >> 16;
            }
        }
append:
        {
            register SceneNode **outputHead __asm__("r3") = retainedHead;

            KEEP_LOW(outputHead);
            if (*outputHead == 0) {
                *outputHead = node;
            } else {
                register SceneNode *tail __asm__("r4") = locals.tail;
                register u32 linkOffset __asm__("r5");
                register SceneNode **link __asm__("r0");

                KEEP_LOW(tail);
                linkOffset = NODE_OFFSET(outputNext);
                KEEP_LOW(linkOffset);
                link = (SceneNode **)((u8 *)tail + linkOffset);
                KEEP_LOW(link);
                *link = node;
            }
        }
        locals.tail = node;

        {
            register u32 siblingOffset __asm__("r6") = NODE_OFFSET(sibling);
            register SceneNode **siblingSlot __asm__("r0");
            SceneNode *sibling;

            KEEP_LOW(siblingOffset);
            siblingSlot = (SceneNode **)((u8 *)node + siblingOffset);
            KEEP_LOW(siblingSlot);
            sibling = *siblingSlot;
            if (sibling != 0) {
                previous = node;
                node = sibling;
                goto walk;
            }
        }
backtrack:
        if (node != locals.root) {
            register u32 parentOffset __asm__("r1");
            register SceneNode **parentSlot __asm__("r0");

            previous = node;
            parentOffset = NODE_OFFSET(parent);
            KEEP_LOW(parentOffset);
            parentSlot = (SceneNode **)((u8 *)previous + parentOffset);
            KEEP_LOW(parentSlot);
            node = *parentSlot;
            goto walk;
        }
    }
}
