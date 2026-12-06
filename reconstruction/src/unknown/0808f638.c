#include "symbol-map/unknown_rom.h"

typedef struct SceneNode SceneNode;
typedef struct SceneTree SceneTree;
typedef struct SceneRecord SceneRecord;

enum { SCENE_GRAPHICS_SLOT_OFFSET = 0x154 };

struct SceneRecord {
    unsigned char unknown_00[0x0c];
    short x;
    short y;
    unsigned char unknown_10[4];
    unsigned char flip_x;
    unsigned char flip_y;
    unsigned char unknown_16;
    unsigned char variant;
    unsigned char mosaic;
    unsigned char color_mode;
    unsigned char palette_adjustment;
    unsigned char unknown_1b;
    unsigned short tile_offset;
    unsigned char priorities[16];
    unsigned char base_priorities[16];
    unsigned char unknown_3e;
    unsigned char entry_limit;
    unsigned char unknown_40[0x110];
    SceneTree *tree;
    const unsigned char *graphics;
    unsigned char unknown_158[0x10];
    SceneRecord *next;
};

typedef struct {
    SceneRecord *record;
    /* The traversal reads the two mode bytes independently. The high byte
       of this allocation unit is padding, outside the callback contract. */
    unsigned int minimum_priority : 8;
    unsigned int previous_mode : 8;
    unsigned int mode : 8;
} SceneRenderView;

typedef void (*ResetPriorities)(SceneRecord *head);
typedef void (*DrawPieces)(const unsigned char *graphics, int x, int y,
                           unsigned char variant, unsigned char mosaic,
                           unsigned char color_mode, unsigned char flip_x,
                           unsigned char flip_y, unsigned int tile_offset,
                           const unsigned char *priorities,
                           unsigned int palette_adjustment, int entry_limit);
typedef void (*VisitSceneNode)(SceneNode *node, SceneRenderView *view);

extern unsigned int data_03005F2C;
extern DrawPieces data_0839402C;

#define SCENE_ROOT (*(SceneRecord **)(&data_03005F2C))
#define RESET_PRIORITIES (*(ResetPriorities *)data_0839401C)
#define DRAW_PIECES (*(DrawPieces *)(&data_0839402C))

extern void CoreFrontier_0008F414(SceneRecord *root, SceneRecord **head);
extern void func_08021FB4(SceneTree *tree, VisitSceneNode visit, SceneRenderView *view);
extern void func_0808F1F4(SceneNode *node, SceneRenderView *view);

void SceneRegisteredRoot_0008F638(void)
{
    SceneRecord *head;
    SceneRenderView view;
    SceneRecord *root = SCENE_ROOT;

    if (root != 0) {
        SceneRecord *record;
        head = 0;
        CoreFrontier_0008F414(root, &head);
        RESET_PRIORITIES(head);

        record = head;
        if (record != 0) {
            DrawPieces *draw_slot = &DRAW_PIECES;
            SceneRecord *next;
            const unsigned char *graphics;

            __asm__("" : "+r"(draw_slot));
            goto render_record;
            do {
                record = next;
render_record:
                {
                    unsigned char *record_bytes = (unsigned char *)record;
                    register unsigned int slot_offset __asm__("r1") = SCENE_GRAPHICS_SLOT_OFFSET;

                    /* Keep the offset live from the graphics slot to the tree slot. */
                    __asm__("" : "+l"(slot_offset));
                    graphics = *(const unsigned char **)(record_bytes + slot_offset);
                    if (graphics != 0) {
                        SceneTree *volatile *tree;
                        register SceneTree *volatile *slot __asm__("r0");
                        register SceneTree *tree_value __asm__("r1");

                        slot_offset -= sizeof(SceneTree *);
                        slot = (SceneTree *volatile *)(record_bytes + slot_offset);
                        __asm__("" : "+l"(slot));
                        tree_value = *slot;
                        tree = slot;
                        __asm__("" : "+l"(tree_value));
                        if (tree_value == 0) {
                            (*draw_slot)(graphics, record->x, record->y,
                                        record->variant, record->mosaic, record->color_mode,
                                        record->flip_x, record->flip_y, record->tile_offset,
                                        record->priorities, record->palette_adjustment,
                                        record->entry_limit);
                        } else {
                            int maximum = 2;
                            int minimum = 4;
                            const unsigned char *priority = record->priorities;
                            int low_count = graphics[0];
                            register int remaining __asm__("r0") = graphics[1];

                            remaining <<= 8;
                            remaining |= low_count;
                            __asm__("" : "+l"(remaining));

                            if (remaining > 0) {
                                do {
                                    int value = *priority;
                                    if (value > maximum)
                                        maximum = value;
                                    if (value < minimum)
                                        minimum = value;
                                    --remaining;
                                    ++priority;
                                } while (remaining > 0);
                            }

                            view.record = record;
                            view.minimum_priority = minimum;
                            view.previous_mode = maximum;
                            view.mode = minimum;
                            func_08021FB4(*tree, func_0808F1F4, &view);
                        }
                    }
                }

                next = record->next;
            } while (next != 0);
        }
    }
}
