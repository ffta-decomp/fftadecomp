/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0809A09C.c
 * Original SHA-256: a68050fdb69359297da905dbf16812f3482bd6afe4af702bb932c3545383cb3c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x40];
    void *owner;
    u8 unknown_44[8];
    void *entries[2];
} EntrySlots;

extern void func_08021BD4(void *owner, void *entry);

/* 0x0809A09C: 42 bytes. */
void func_0809A09C(EntrySlots *slots)
{
    s32 i;

    for (i = 0; i < 2; ++i) {
        if (slots->entries[i] != 0) {
            func_08021BD4(slots->owner, slots->entries[i]);
            slots->entries[i] = 0;
        }
    }
}
