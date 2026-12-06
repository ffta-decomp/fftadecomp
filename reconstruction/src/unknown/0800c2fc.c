/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800C2FC.c
 * Original SHA-256: cc7cf271ca5e840dc676c46af49e24b1ffe19630f7ea13583f6d5a369d087652
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0800C2FC..0x0800C344: 72 target bytes. */
typedef struct {
    u8 *allocation;
    u8 unknown_04[0x20];
    void *head;
} AllocationRecord0800C2FC;

extern u8 g_records_02009000[];
extern void *data_02008FF8;
extern void func_0800C1C8(u8 index);
extern void func_08007170(void *owner, u8 *object);

void func_0800C2FC(void)
{
    u16 index = 0;

    do {
        func_0800C1C8(index);
    } while (++index < 2);
    index = 0;
    do {
        AllocationRecord0800C2FC *record =
            (AllocationRecord0800C2FC *)(g_records_02009000 + index * 40);

        if (record->allocation != 0)
            func_08007170(data_02008FF8, record->allocation);
    } while (++index < 2);
}
