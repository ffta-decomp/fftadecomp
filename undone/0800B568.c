typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct RenderNode;
struct RenderRecord {
    u8 *destination;
    u8 *source;
    u16 field08, field0a, field0c, transfer_bytes;
    u16 flags, field12;
    u32 fill_value;
    u8 unknown18[6];
    u16 x, y, field22;
    struct RenderNode *head;
};
struct RenderNode {
    u8 record_index, state;
    u16 flags;
    u8 unknown04[4];
    u8 x, y;
    u8 unknown0a[10];
    u8 *data;
    u8 unknown18[6];
    u8 bound_x, bound_y;
    struct RenderNode *previous, *next;
};
extern int RetailCall_0800aea0(struct RenderNode *);
extern void RetailCall_0800aca8(struct RenderNode *, s16, u16 *, u16 *, u16 *, u16 *);
extern void RetailCall_0800add8(struct RenderNode *, u32, u32 *, u16 *, u16 *, u16 *, u16 *);
extern void RetailCall_0800a71c(u8 *, struct RenderNode *, u8, u8, u32);
extern void RetailCall_0800aa54(u8 *, struct RenderNode *, u8, u8);
extern u32 RetailCall_0800af04(struct RenderNode *, u16);
extern void RetailCall_08007170(void *, struct RenderNode *);
extern void RetailCall_08141868(const void *, void *, u32);
extern void RetailCall_08000adc(void *, void *, void *, u32);
extern void RetailCall_08000c08(void *, void *, void *, u32, u32, u32, u32);
extern void RetailCall_0800b0ac(u8);

#define RECORDS ((struct RenderRecord *)0x02009000)
#define TRANSFER_INDEX (*(volatile u8 *)0x02009050)
#define TRANSFER_SLOTS ((u8 *)0x02009058)

typedef char record_size_check[sizeof(struct RenderRecord) == 40 ? 1 : -1];
typedef char node_size_check[sizeof(struct RenderNode) == 40 ? 1 : -1];

void CoreFrontier_0000B568(void)
{
    volatile u32 fill_value;
    u16 selector, update_state, anchor_x, anchor_y;
    u16 width, height, origin_x, origin_y;
    u32 offset_with_anchor, offset_without_anchor;
    struct RenderRecord *record;
    struct RenderNode *node, *next;
    u16 index = 0;

    do {
        record = &RECORDS[index];
        node = record->head;
        if (node != 0) {
            int clear_enabled = 1;
            u16 flags;
            asm("" : "+r" (clear_enabled));
            flags = record->flags;
            if (!(flags & 8))
                record->flags = flags | 16;
            flags = record->flags;
            if (!(clear_enabled & flags) || (flags & 2)) {
                if (!(flags & 16))
                    clear_enabled = 0;
                if (clear_enabled) {
                    fill_value = record->fill_value;
                    RetailCall_08141868((const void *)&fill_value, record->destination,
                                       (record->transfer_bytes >> 2) | 0x01000000);
                    record->flags &= 0xfffd;
                }
            }

            while (node != 0) {
                next = node->next;
                if (node->state != 1) {
                    if (node->flags & 8) {
                        struct RenderRecord *target;
                        u32 flip_mask;
                        int flip_x, flip_y;
                        int frame = (s16)RetailCall_0800aea0(node);
                        u16 *selector_out = &selector;
                        u16 *state_out = &update_state;
                        u16 *anchor_x_value = &anchor_x;
                        u16 *anchor_y_value = &anchor_y;
                        asm("" : : "r" (frame));
                        asm("" : "+r" (anchor_x_value), "+r" (anchor_y_value));
                        asm("" : "+r" (selector_out));
                        RetailCall_0800aca8(node, frame,
                                           selector_out, state_out, anchor_x_value, anchor_y_value);
                        RetailCall_0800add8(node, selector & 0x3fff, &offset_with_anchor,
                                           ({ u16 *width_out = &width;
                                              asm("" : "+r" (width_out));
                                              width_out; }),
                                           &height, &origin_x, &origin_y);
                        flip_mask = 0;
                        flip_x = 0;
                        flip_y = 0;
                        if (selector & 0x4000) { flip_mask = 0x400; flip_x = 1; }
                        if ((s16)selector & 0x8000) { flip_mask |= 0x800; flip_y = 1; }
                        selector &= 0x3fff;
                        flags = node->flags;
                        if (flags & 0x400) flip_x ^= 1;
                        if (flags & 0x800) flip_y ^= 1;
                        target = &RECORDS[node->record_index];
                        if (flags & 1) {
                            u32 any_mode = flags | 0x200;
                            asm("" : "+r" (any_mode));
                            if (any_mode) {
                                target->x = (flip_x ? width * 8 - origin_x : origin_x) - *anchor_x_value;
                                if (flip_y) {
                                    struct RenderRecord *y_record = &RECORDS[node->record_index];
                                    u32 y_value = height * 8;
                                    y_value -= origin_y;
                                    y_value -= *anchor_y_value;
                                    y_record->y = y_value;
                                } else {
                                    struct RenderRecord *y_record = &RECORDS[node->record_index];
                                    u32 y_value = origin_y;
                                    y_value -= *anchor_y_value;
                                    y_record->y = y_value;
                                }
                            }
                            if (target->flags & 16)
                                RetailCall_0800a71c(node->data + offset_with_anchor,
                                                   node, node->x, node->y, flip_mask);
                        } else {
                            u32 any_mode = flags | 0x200;
                            asm("" : "+r" (any_mode));
                            if ((u16)any_mode) {
                                target->x = origin_x - *anchor_x_value;
                                RECORDS[node->record_index].y = origin_y - *anchor_y_value;
                            }
                            if (target->flags & 16)
                                RetailCall_0800aa54(node->data + offset_with_anchor, node, node->x, node->y);
                        }
                        target->flags &= 0xffef;
                        if ((u8)RetailCall_0800af04(node, update_state))
                            target->flags |= 16;
                    } else {
                        struct RenderRecord *target;
                        u32 flip_mask;
                        int flip_x, flip_y;
                        int frame = (s16)RetailCall_0800aea0(node);
                        u16 *selector_out = &selector;
                        asm("" : : "r" (frame));
                        asm("" : "+r" (selector_out));
                        RetailCall_0800aca8(node, frame,
                                           selector_out, &update_state, &anchor_x, &anchor_y);
                        RetailCall_0800add8(node, selector & 0x3fff, &offset_without_anchor,
                                           ({ u16 *width_out = &width;
                                              asm("" : "+r" (width_out));
                                              width_out; }),
                                           &height, &origin_x, &origin_y);
                        flip_mask = 0;
                        flip_x = 0;
                        flip_y = 0;
                        if (selector & 0x4000) { flip_mask = 0x400; flip_x = 1; }
                        if ((s16)selector & 0x8000) { flip_mask |= 0x800; flip_y = 1; }
                        selector &= 0x3fff;
                        flags = node->flags;
                        if (flags & 0x400) flip_x ^= 1;
                        if (flags & 0x800) flip_y ^= 1;
                        target = &RECORDS[node->record_index];
                        if (flags & 1) {
                            u8 *data = node->data + offset_without_anchor;
                            if (flags & 0x1000) {
                                if (target->flags & 16) {
                                    u16 y = node->y;
                                    u8 bound_y = node->bound_y;
                                    if (y < bound_y) {
                                        u8 bound_x = node->bound_x;
                                        do {
                                            u16 x = node->x;
                                            while (x < bound_x) {
                                                RetailCall_0800a71c(data, node, (u8)x, (u8)y, flip_mask);
                                                x = x + width;
                                            }
                                            y = y + height;
                                        } while (y < bound_y);
                                    }
                                }
                            } else {
                                u32 any_mode = flags | 0x200;
                                asm("" : "+r" (any_mode));
                                if ((u16)any_mode) {
                                    target->x = flip_x ? width * 8 - origin_x : origin_x;
                                    if (flip_y) {
                                        struct RenderRecord *y_record = &RECORDS[node->record_index];
                                        u32 y_value = height * 8;
                                        y_value -= origin_y;
                                        y_record->y = y_value;
                                    } else {
                                        struct RenderRecord *y_record = &RECORDS[node->record_index];
                                        u32 y_value = origin_y;
                                        y_record->y = y_value;
                                    }
                                }
                                if (target->flags & 16)
                                    RetailCall_0800a71c(data, node, node->x, node->y, flip_mask);
                            }
                        } else {
                            u32 any_mode = flags | 0x200;
                            asm("" : "+r" (any_mode));
                            if ((u16)any_mode) {
                                target->x = origin_x;
                                RECORDS[node->record_index].y = origin_y;
                            }
                            if (target->flags & 16)
                                RetailCall_0800aa54(node->data + offset_without_anchor, node, node->x, node->y);
                        }
                        target->flags &= 0xffef;
                        if ((u8)RetailCall_0800af04(node, update_state))
                            target->flags |= 16;
                    }
                    {
                    u32 state_after_render = node->state;
                    asm("" : "+r" (state_after_render));
                    if (state_after_render == 1 && (node->flags & 0x80) && node != 0) {
                        struct RenderNode *previous = node->previous;
                        struct RenderNode *following = node->next;
                        if (previous != 0)
                            previous->next = following;
                        else
                            RECORDS[node->record_index].head = following;
                        if (following != 0)
                            following->previous = previous;
                        RetailCall_08007170(*(void **)0x02008ff8, node);
                    }
                    }
                }
                node = next;
            }

            {
                u32 segments = 0;
                if (record->field08 == 0) {
                    if (record->field0a == 0x4000)
                        segments = 2;
                    else if (record->field0a == 0xc000)
                        segments = 4;
                }
                if (segments == 0) {
                    u32 next_index = TRANSFER_INDEX + 1;
                    TRANSFER_INDEX = next_index;
                    if ((u8)next_index > 7)
                        TRANSFER_INDEX = segments;
                    RetailCall_08000adc(TRANSFER_SLOTS + TRANSFER_INDEX * 28,
                                       record->destination, record->source, record->transfer_bytes >> 2);
                } else {
                    u16 segment = 0;
                    while (segment < segments) {
                        u16 destination_offset = (u16)(((segment >> 1) << 12) + ((segment & 1) << 6));
                        u16 source_offset = (u16)(segment << 11);
                        u8 *destination = record->destination + destination_offset;
                        u8 *source = record->source + source_offset;
                        u32 next_index = TRANSFER_INDEX + 1;
                        TRANSFER_INDEX = next_index;
                        if ((u8)next_index > 7)
                            TRANSFER_INDEX = 0;
                        RetailCall_08000c08(TRANSFER_SLOTS + TRANSFER_INDEX * 28,
                                           destination, source, 16, 32, 128, 64);
                        segment++;
                    }
                }
            }
            RetailCall_0800b0ac((u8)index);
        }
        index++;
    } while (index <= 1);
}
