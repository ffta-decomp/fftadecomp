/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DCBBC.c
 * Original SHA-256: 925132f0423aa02e535aa49f7f0175cfa8ac98a0046049a02ed20cd9b6c1cc49
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x080DCBBC..0x080DCD06: 330 bytes, 151 instructions. */
extern void *func_0800A654(u32 size);
extern void func_0800A668(void *allocation);
extern void *func_08096D7C(void);
extern u8 func_08099CDC(void *context, u32 *entries);
extern u8 func_08099D08(void *context, u32 *entries);
extern u8 func_08099D34(void *context, u32 *entries);

static inline u8 copy_and_free(u32 *destination, u32 *source, u8 count)
{
    u8 i;

    for (i = 0; i < count; i++) {
        destination[i] = source[i];
    }
    func_0800A668(source);
    return count;
}

u8 func_080DCBBC(u32 *destination)
{
    u32 *candidates = func_0800A654(0xC0);
    u32 *excluded = candidates + 24;
    u32 *temporary = func_0800A654(0x60);
    u8 count = func_08099CDC(func_08096D7C(), temporary);
    u8 candidate_count;
    s32 second_count;
    u16 third_count;
    u32 *append;

    candidate_count = copy_and_free(candidates, temporary, count);

    temporary = func_0800A654(0x60);
    count = func_08099D08(func_08096D7C(), temporary);
    second_count = copy_and_free(excluded, temporary, count);
    append = (u32 *)(second_count * sizeof(*excluded) + (u32)excluded);
    temporary = func_0800A654(0x60);
    third_count = func_08099D34(func_08096D7C(), temporary);
    third_count = copy_and_free(append, temporary, third_count);

    {
        u8 written = 0;
        u8 i;
        for (i = 0; i < candidate_count; i++) {
            u8 j;

            for (j = 0; j < second_count + third_count; j++) {
                if (candidates[i] == excluded[j]) {
                    break;
                }
            }
            if (j == second_count + third_count) {
                destination[written] = candidates[i];
                written++;
            }
        }
        func_0800A668(candidates);
        return written;
    }
}
