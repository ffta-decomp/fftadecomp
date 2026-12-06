/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D7ABC.c
 * Original SHA-256: 71fad9a21c9e5abb65087008d9bf88cc3e28919fff1ba3ee51812e8163a32806
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x080D7ABC..0x080D7AE8: 44 bytes. */
extern u32 IsTaskStateTwo(u32 handle) __asm__("func_08005BB0");
extern void RemoveCurrentGroupTask(u32 handle) __asm__("func_08005B58");

static inline u8 TaskHandleWordIsStateTwo(u32 handle)
{
    if (IsTaskStateTwo(handle) != 0)
        return 1;
    return 0;
}

u32 PollAndReleaseTaskHandleWord(u32 handle) __asm__("func_080D7ABC");
u32 PollAndReleaseTaskHandleWord(u32 handle)
{
    if (handle != 0 && TaskHandleWordIsStateTwo(handle)) {
        RemoveCurrentGroupTask(handle);
        return 0;
    }
    return handle;
}
