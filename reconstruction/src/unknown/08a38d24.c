/* Upstream: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08A38D24.c.
 * ROM storage08A38D24; original IWRAM execution03006170. Source reuse, not independent authorship.
 * No additional license grant inferred; see data/source-origins/08a38d24.json. */
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

/* Complete [0x08A38D24, 0x08A38E9E): 378 bytes, 187 instructions and one literal
 * word.  0808F74C copies this overlay to IWRAM.
 */

/* The count is read with two ldrb, lsls #8 and an orrs whose destination is
 * the high byte's register (0x08A38D56..0x08A38D66): the unaligned-halfword
 * order agbcc emits for a packed u16.  An explicit p[0] | p[1] << 8 leaves the
 * result in the low byte's register instead.  0808F638 reads the same header
 * the same way at 0x0808F6D6; 08138B4C is a matched packed-field precedent. */
typedef struct {
    u16 count;
} __attribute__((packed)) Header08A38D24;

/* (left, right) at +0 and (top, bottom) at +8 are min/max pairs: every test
 * compares one box's minimum against the other's maximum. */
typedef struct {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
} Bounds08A38D24;

typedef struct Object08A38D24 {
    u8 unknown_000[0x1E];
    u8 layer[16];
    u8 base_layer[16];
    u8 part_count;
    u8 unknown_03F;
    Bounds08A38D24 parts[16];
    Bounds08A38D24 bounds;
    u8 unknown_150[4];
    const Header08A38D24 *data;
    u8 unknown_158[0x10];
    struct Object08A38D24 *next;
} Object08A38D24;

extern u8 data_03005F28;

/* The ROM repeats this four-compare test for the two bounding boxes
 * (0x08A38DD4..0x08A38DF2) and for each pair of parts (0x08A38E2E..0x08A38E4C). */
#define OVERLAPS(a, b) ((a)->top < (b)->bottom && (a)->bottom > (b)->top \
                        && (a)->left < (b)->right && (a)->right > (b)->left)

/* The ROM reads the count (0x08A38D56) before it forms the destination and
 * source addresses (0x08A38D5C..0x08A38D64) and finishes the count into the
 * loop counter after them (0x08A38D66): an inlined call evaluates its
 * arguments and then binds them to its parameters in that order. */
static inline void copy_bytes(u8 *dst, const u8 *src, s32 size)
{
    for (; size > 0; size--)
        *dst++ = *src++;
}

void func_08A38D24(Object08A38D24 *head)
{
    s32 i, j;
    Object08A38D24 *object;
    Object08A38D24 *other;
    Bounds08A38D24 *part;
    Bounds08A38D24 *other_part;
    u8 *layer;
    u8 *other_layer;

    if (data_03005F28)
        return;

    /* The exit test sits after the body and the advance after the exit test:
     * the entry branches past the loop-top copy (0x08A38D42) and the bottom
     * test loads next into r0 for the copy at 0x08A38D48.  0808F638 walks its
     * list the same way (0x0808F668, 0x0808F678). */
    object = head;
    if (object) {
        for (;;) {
            if (object->data)
                copy_bytes(object->layer, object->base_layer, object->data->count);
            if (object->next == 0)
                break;
            object = object->next;
        }
    }

    for (object = head; object; object = object->next) {
        if (object->part_count == 0 || object->data == 0)
            continue;
        for (other = object->next; other; other = other->next) {
            if (other->data == 0 || other->part_count == 0)
                continue;
            if (!OVERLAPS(&object->bounds, &other->bounds))
                continue;
            for (i = 0, part = object->parts, layer = object->layer;
                 i < object->part_count; i++, part++, layer++) {
                if (*layer == 2)
                    continue;
                for (j = 0, other_part = other->parts, other_layer = other->layer;
                     j < other->part_count; j++, other_part++, other_layer++) {
                    if (OVERLAPS(part, other_part) && *other_layer < *layer)
                        *other_layer = *layer;
                }
            }
        }
    }
}
