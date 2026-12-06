#include "graphics/animation.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08010D2C.c; SHA256 200af7fa15e23fa9ba56966796a61cac2a555ba5bbc41185f9779e5b2ddbfb27; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete [0x08010D2C, 0x08010DCE): 162 bytes, 81 instructions. */
/* Point a sprite at the cell of its current step; flag 0x40 counts the steps
 * from the end of the frame. */

typedef struct ObjectAnimationCellView {
    u8 active;
    u8 unknown_01[3];
    const u8 *data;
    const u8 *frames;
    u16 frame;
    s16 index;
    u8 unknown_10[2];
    u16 frame_count;
    u16 flags;
    u16 unknown_16;
    const u8 *current;
} ObjectAnimationCellView;

/* A frame is a step count followed by its steps.  Frames are not aligned in
 * the frame data: the halfwords are read bytewise.  Flag 0x4000 selects the
 * frames with byte-sized steps. */
typedef struct __attribute__((packed)) {
    u16 count;
    struct __attribute__((packed)) {
        u8 cell;
        u8 duration;
    } steps[0];
} CompactAnimationSequence;

typedef struct __attribute__((packed)) {
    u16 count;
    struct __attribute__((packed)) {
        u16 cell;
        u16 duration;
    } steps[0];
} WideAnimationSequence;

/* -1 selects the sprite's own frame or step, as in func_0801075C. */
static inline s32 get_cell(ObjectAnimationCellView *sprite, s16 frame, s16 index)
{
    if (frame == -1)
        frame = sprite->frame;
    if (index == -1)
        index = sprite->index;
    if (sprite->flags & ANIMATION_COMPACT_SEQUENCES) {
        const CompactAnimationSequence *compact = (const CompactAnimationSequence *)
            (sprite->frames + ((const u16 *)sprite->frames)[frame]);

        return compact->steps[index].cell;
    } else {
        const WideAnimationSequence *wide = (const WideAnimationSequence *)
            (sprite->frames + ((const u32 *)sprite->frames)[frame]);

        return wide->steps[index].cell;
    }
}

void SelectObjectAnimationStepCell(ObjectAnimationCellView *sprite) __asm__("func_08010D2C");

void SelectObjectAnimationStepCell(ObjectAnimationCellView *sprite)
{
    const u8 **current = &sprite->current;
    s16 count = sprite->frame_count;
    s16 index = sprite->index;
    s16 cell;

    if (sprite->flags & ANIMATION_REVERSE_INDEX)
        index = count - index - 1;
    cell = get_cell(sprite, -1, index);
    if (sprite->flags & ANIMATION_COMPACT_FRAME_OFFSETS)
        *current = sprite->data + ((const u16 *)sprite->data)[cell];
    else
        *current = sprite->data + ((const u32 *)sprite->data)[cell];
}
