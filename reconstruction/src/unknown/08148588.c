/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08148588.c
 * Original SHA-256: 3b522545410eb7eb452613954b4887f456e9481954763dd74fd31e4eab680ef0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x08148588..0x081485AC: 36 bytes. */
typedef struct StateNode {
    u16 status;
    u8 unknown_02[0x26];
    struct StateNode *next;
} StateNode;

typedef struct {
    u32 unknown_00;
    StateNode *head;
} StateList;

extern StateList data_03003C60;

void func_08148588(void)
{
    StateNode *node = data_03003C60.head;

    while (node != 0) {
        if (node->status == 1)
            node->status = 2;
        node = node->next;
    }
}
