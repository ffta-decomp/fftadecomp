/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080BA818.c
 * Original SHA-256: 6971526da8dd695d3e261e6046d0c66cde0ecc02b94ba4b882d8cb06632d2cf2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x080BA818..0x080BA878: 96 bytes, 47 Thumb instructions. */
typedef struct TileNode TileNode;
struct TileNode {
    u32 unknown_00;
    u8 active;
    u8 x;
    u8 y;
    u8 map_value;
    TileNode *next;
};

typedef struct {
    TileNode *head;
    TileNode entries[13];
} TileList;

extern u8 ReadBattleGridCellPayload(u8 x, u8 y) __asm__("func_0801CC18");

static inline TileNode *find_free_node(TileList *list)
{
    s32 i;
    for (i = 0; i < 13; i++) {
        if (list->entries[i].active == 0) {
            return &list->entries[i];
        }
    }
    return 0;
}

void AppendBattleTileNode(TileList *list_arg, u32 x_arg, u32 y_arg) __asm__("func_080BA818");
/* Retail relies on a free slot and preserves the empty-list next field. */
void AppendBattleTileNode(TileList *list_arg, u32 x_arg, u32 y_arg)
{
    u8 x = x_arg;
    u8 y = y_arg;
    TileList *list = list_arg;
    TileNode *node = find_free_node(list);
    TileNode *tail;

    node->active = 1;
    node->x = x;
    node->y = y;
    node->map_value = ReadBattleGridCellPayload(x, y);
    if (list->head == 0) {
        list->head = node;
    } else {
        tail = list->head;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = node;
        node->next = 0;
    }
}
