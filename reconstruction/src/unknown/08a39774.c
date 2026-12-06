#include "ffta/types.h"

typedef struct SpriteNode SpriteNode;
struct SpriteNode {
    u8 reserved[348];
    SpriteNode *first_child;
    SpriteNode *second_child;
    SpriteNode *parent;
};

extern SpriteNode *SpriteNodeInsertRoot;
extern s32 CompareSpriteNodes(const SpriteNode *current, const SpriteNode *incoming);

void InsertSpriteNode(SpriteNode *root, SpriteNode *node)
    asm("Embedded42_00A39774");

void InsertSpriteNode(SpriteNode *root, SpriteNode *node)
{
    SpriteNode **slot;
    SpriteNode **parent_slot;
    SpriteNode *child;

    node->first_child = 0;
    node->second_child = 0;
    if (root == 0) {
        SpriteNodeInsertRoot = node;
        return;
    }

    parent_slot = &node->parent;
    asm ("" : "+r" (parent_slot));

compare:
    if (CompareSpriteNodes(root, node)) {
        slot = &root->second_child;
        child = *slot;
        asm ("" : "+r" (child));
        if (child != 0)
            goto advance;
        asm ("" : "+r" (slot));
        goto attach;
    }

    slot = &root->first_child;
    child = *slot;
    if (child == 0)
        goto attach;

advance:
    root = child;
    goto compare;

attach:
    *slot = node;
    *parent_slot = root;
}
