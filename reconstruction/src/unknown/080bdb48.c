/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080BDB48.c
 * Original SHA-256: 9bf81e3c9c978f433db9cfc6c2d7f01de9a536c559908a047d5adde941eb7ad7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct Node080BDB48 {
    u32 unknown_00;
    struct Node080BDB48 *next;
} Node080BDB48;

/* Complete [0x080BDB48, 0x080BDB5E): 22 bytes. */
u32 func_080BDB48(Node080BDB48 *node)
{
    u32 count = 0;

    while (node != 0) {
        count++;
        node = node->next;
    }
    return count;
}
