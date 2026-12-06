/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08005BDC.c
 * Original SHA-256: 646a95c775ba63103f97d64e68980fb150f13d0eb7e4c13044f0a6ab9adb7fc0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct ListNode08005BDC {
    u8 unknown_00[8];
    struct ListNode08005BDC *next;
} ListNode08005BDC;

typedef struct {
    u8 unknown_00[0x10];
    ListNode08005BDC *head;
} List08005BDC;

/* 0x08005BDC..0x08005BF8: 28 bytes, 14 instructions. */
ListNode08005BDC *func_08005BDC(List08005BDC *list, s32 index)
{
    ListNode08005BDC *node = list->head;

    if (node && index > 0) {
        do {
            node = node->next;
            --index;
        } while (index > 0 && node);
    }
    return node;
}
