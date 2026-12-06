/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08021064.c
 * Original SHA-256: f24bd0a0c40f9b1384d678c86b3a8b9b05cad13beb13d08bbb906c9a7a899d96
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct __attribute__((packed)) {
    u8 data0;
    u8 shape;
    u8 data2;
    u8 size;
    u8 data4;
    u8 data5;
} SpriteEntry;

typedef struct __attribute__((packed)) {
    u16 count;
    SpriteEntry entries[0];
} SpriteList;

s32 func_08021064(SpriteList *list)
{
    SpriteEntry *entry = list->entries;
    s32 total = 0;
    s32 index = 0;

    if (index < list->count) {
        do {
        if ((entry->shape >> 6) == 0) {
            switch (entry->size >> 6) {
            case 0:
                total += 1;
                break;
            case 1:
                total += 4;
                break;
            case 2:
                total += 16;
                break;
            default:
                total += 64;
                break;
            }
        } else {
            switch (entry->size >> 6) {
            case 0:
                total += 2;
                break;
            case 1:
                total += 4;
                break;
            case 2:
                total += 8;
                break;
            default:
                total += 32;
                break;
            }
        }
            index++;
            entry++;
        } while (index < list->count);
    }
    return total;
}
