/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801075C.c
 * Original SHA-256: e207de1b764ad49d35a189ab71d482fb465d58c8116961859c3ca89dba91a36f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "graphics/animation.h"

struct ObjectAnimationSequenceView {
    u8 unknown_00[8];
    const u8 *sequences;
    u16 sequence_index;
    u8 unknown_0e[6];
    u16 flags;
};

static inline u16 ReadUnalignedSequenceHalfword(const u8 *data)
{
    u32 low = data[0];

    return (data[1] << 8) | low;
}

/* 0x0801075C..0x080107D4: 120 bytes. */
u16 CountObjectAnimationSteps(const struct ObjectAnimationSequenceView *table, u16 index, u16 format)
    __asm__("func_0801075C");

u16 CountObjectAnimationSteps(const struct ObjectAnimationSequenceView *table, u16 index, u16 format)
{
    u16 count = index;

    if ((s16)index == -1)
        count = table->sequence_index;
    if (format == 0)
        format = table->flags;
    if (format & ANIMATION_COMPACT_SEQUENCES) {
        s32 selected = (s16)count;
        const u8 *data = table->sequences;

        data += ((const u16 *)data)[selected];
        count = ReadUnalignedSequenceHalfword(data);
    } else {
        s32 selected = (s16)count;
        const u8 *data = table->sequences;
        s32 last;

        data += ((const u32 *)data)[selected];
        count = ReadUnalignedSequenceHalfword(data);
        last = count - 1;
        data += last * 4;
        if (ReadUnalignedSequenceHalfword(data + 4) == 999)
            count = last;
    }
    return count;
}
