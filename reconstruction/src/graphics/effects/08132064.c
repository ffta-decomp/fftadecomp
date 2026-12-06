/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08132064.c
 * Git blob 820bed61908edbd5353c4693ff1525a544e4591c.
 * Original body unchanged; same O2-CORE47-049 export-name-only adaptation.
 */
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08132064.c; original notices retained, no additional license grant. */

typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

typedef struct {
    u8 unknown_00[0xC];
    u8 order[9];
} Unit;

typedef struct {
    u8 unknown_00[8];
    Unit *unit;
    u8 unknown_0C[0x1A];
    u16 flags;
} FlaggedObject;

extern BufferCopier data_0836D4BC[];
extern const u8 data_083A8C0C[];
extern u32 func_08002804(void);

/* Complete [0x08132064, 0x081320E8): 132 bytes, pool words at 0x081320E0 and
 * 0x081320E4 (data_0836D4BC, data_083A8C0C).
 */
void EffectCallback_00132064(FlaggedObject *object)
{
    u8 table[8];
    u8 count;
    s32 i;

    if (object->flags & 0x10)
        return;
    data_0836D4BC[0](table, data_083A8C0C, 8);
    count = 8;
    /* Both exits are in the ROM: cmp r6, #8; bgt at 0x081320CA and
     * cmp r5, #0; bne at 0x081320CE. */
    for (i = 1; i <= 8 && count != 0; i++, count--) {
        s32 index = (s16)func_08002804() % count;
        s32 rest;

        object->unit->order[i] = table[index];
        rest = count - index - 1;
        if (rest != 0)
            data_0836D4BC[0](&table[index], &table[index + 1], rest);
    }
}
