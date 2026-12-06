/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D4774.c
 * Original SHA-256: beb80993cd2175e9769483bc6692df168ce622a689b0368a78943a10fc159471
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x080D4774..0x080D47A0: 44 bytes, 20 instructions. */
extern u32 IsTaskStateTwo(void *task) __asm__("func_08005BB0");
extern void RemoveCurrentGroupTask(void *task) __asm__("func_08005B58");

static inline u8 PaletteTaskIsStateTwo(void *task)
{
    if (IsTaskStateTwo(task)) {
        return 1;
    }
    return 0;
}

void *PollAndReleaseDefinitionPaletteTask(void *task) __asm__("func_080D4774");
void *PollAndReleaseDefinitionPaletteTask(void *task)
{
    if (task && PaletteTaskIsStateTwo(task)) {
        RemoveCurrentGroupTask(task);
        return 0;
    }
    return task;
}
