/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/08021F18/08021F18.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
#include "ffta/types.h"

/* Complete 08021F18..08021FB2, including the callback pointer. */
typedef struct SpriteTreeLinkView SpriteTreeLinkView;
struct SpriteTreeLinkView {
    unsigned char unknown_00[0x3c];
    SpriteTreeLinkView *left;
    SpriteTreeLinkView *right;
    SpriteTreeLinkView *parent;
};
typedef struct {
    unsigned char unknown_00[0x0c];
    SpriteTreeLinkView *root;
} SpriteTreeRootView;

static inline void TraverseSpriteTreeRightNodeLeft(SpriteTreeRootView *tree,
                                 void (*callback)(SpriteTreeLinkView *, void *), void *argument)
{
    SpriteTreeLinkView *root = tree->root;
    SpriteTreeLinkView *node;
    SpriteTreeLinkView *first;
    SpriteTreeLinkView *previous;

    if (root != 0) {
        node = root;
        first = node;
        previous = (SpriteTreeLinkView *)-1;
        do {
            if (node->right != 0 && node->right != previous) {
                if (node->left != previous) {
                    previous = node;
                    node = node->right;
                    continue;
                }
            } else if (node->left != previous) {
                callback(node, argument);
                if (node->left != 0) {
                    previous = node;
                    node = node->left;
                    continue;
                }
            }
            if (node == first)
                return;
            previous = node;
            node = node->parent;
        } while (node != 0);
    }
}

typedef struct {
    s16 x;
    s16 y;
    u8 variant;
    u8 flip_x; /* The original leaves this byte unwritten. */
    u8 flip_y;
    u8 flag_7;
    u8 flag_8;
    u8 offset_9;
    u8 mode;
} DrawArguments;

extern void DrawSpriteTreeNode(SpriteTreeLinkView *node, void *argument)
    __asm__("func_080216F8");

void DrawSpriteTree(SpriteTreeRootView *tree, s32 x, s32 y, u8 variant, u8 unused,
                    u8 flip_y, u8 flag_7, u8 flag_8, u8 offset_9, u8 mode)
    __asm__("func_08021F18");

void DrawSpriteTree(SpriteTreeRootView *tree, s32 x, s32 y, u8 variant, u8 unused,
                    u8 flip_y, u8 flag_7, u8 flag_8, u8 offset_9, u8 mode)
{
    DrawArguments arguments;

    arguments.x = x;
    arguments.y = y;
    arguments.variant = variant;
    arguments.flip_y = flip_y;
    arguments.flag_7 = flag_7;
    arguments.flag_8 = flag_8;
    arguments.offset_9 = offset_9;
    arguments.mode = mode;
    TraverseSpriteTreeRightNodeLeft(tree, DrawSpriteTreeNode, &arguments);
}
