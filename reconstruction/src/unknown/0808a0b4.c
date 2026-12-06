/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0808A0B4.c
 * Original SHA-256: 1f9581bb066376d1884148512a8b4ad1ba8477da8e57f027d4115e75d5c3c2b9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* Complete [0x0808A0B4,0x0808A158): 164 bytes. */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    s32 key;
    s32 value;
} SortEntry0808A0B4;

void func_0808A0B4(SortEntry0808A0B4 *entries, s32 left, s32 right)
{
    s32 i = left;
    s32 j = right;
    s32 pivot = entries[(right + left) / 2].key;

    do {
        while (entries[i].key < pivot)
            i++;
        while (pivot < entries[j].key)
            j--;
        if (i <= j) {
            SortEntry0808A0B4 tmp = entries[i];
            entries[i] = entries[j];
            entries[j] = tmp;
            i++;
            j--;
        }
    } while (i <= j);

    if (left < j)
        func_0808A0B4(entries, left, j);
    if (i < right)
        func_0808A0B4(entries, i, right);
}
