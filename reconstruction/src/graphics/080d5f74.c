/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D5F74.c
 * Original SHA-256: d9c3bcd9cedc8ee3a3f875fcd648f7fbf2349644c84efcf27c391d1de3fcd33b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

extern void UnlinkObjectAnimationEntry(void *object) __asm__("func_08011428");

/* Complete [0x080D5F74, 0x080D5FA4): 48 bytes, 23 instructions. */
void UnlinkAndClearObjectAnimationSlots(void **objects, u16 count)
    __asm__("func_080D5F74");

void UnlinkAndClearObjectAnimationSlots(void **objects, u16 count)
{
    u16 index;

    for (index = 0; index < count; index++) {
        if (objects[index] != 0) {
            UnlinkObjectAnimationEntry(objects[index]);
            objects[index] = 0;
        }
    }
}
