#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/080D5CC0.c; original notices retained, no additional license grant. */
#include "graphics/packed_kind2_resource.h"

/* Complete [0x080D5CC0, 0x080D5DD2): 274 bytes.
 */

struct PackedKind2ResourceHeader {
    u16 flags;
    u16 payload_offset;
    u8 entry_data[0];
} __attribute__((packed));

extern u32 CreateKind2ObjectWordReturnNarrowArgsView(const void *entries, const void *data, u16 index,
                        u8 layer, s16 x, s16 y, s16 width, s16 parameter_8,
                        u8 parameter_9, u16 attributes) __asm__("func_08011348");
extern void SetKind2ObjectOptionByteNarrowView(void *object, u8 option_byte) __asm__("func_08011138");
extern void ReadCurrentCoordinatesSignedView(s16 *x, s16 *y) __asm__("func_0801E6F0");

/* Only the bit-to-attribute mapping is known here. The byte written at
 * object+0x2A has no confirmed palette meaning in the selected producer. */
enum {
    PACKED_KIND2_RESOURCE_FLAG2 = 4,
    PACKED_KIND2_RESOURCE_FLAG3 = 8,
    KIND2_OBJECT_ATTRIBUTE_2000 = 0x2000,
    KIND2_OBJECT_ATTRIBUTE_4000 = 0x4000
};

u32 CreateKind2ObjectFromPackedResource(const struct PackedKind2ResourceHeader *header,
                 u16 index, s16 x, s16 y, s16 parameter_8,
                 u8 parameter_9, u8 option_byte, u8 use_current_coordinate_offset)
{
    const void *entries = header->entry_data;
    const void *data = (const u8 *)header + header->payload_offset;
    u16 attributes = 0;
    u32 object;
    s16 offset_x, offset_y;

    if (header->flags & PACKED_KIND2_RESOURCE_FLAG2)
        attributes |= KIND2_OBJECT_ATTRIBUTE_2000;
    if (header->flags & PACKED_KIND2_RESOURCE_FLAG3)
        attributes |= KIND2_OBJECT_ATTRIBUTE_4000;
    if (use_current_coordinate_offset == 0) {
        object = CreateKind2ObjectWordReturnNarrowArgsView(entries, data, index, 0,
                               x, y, 0, parameter_8, parameter_9, attributes);
    } else {
        ReadCurrentCoordinatesSignedView(&offset_x, &offset_y);
        object = CreateKind2ObjectWordReturnNarrowArgsView(entries, data, index, 1,
                               x + offset_x, y + offset_y, 0, parameter_8,
                               parameter_9, attributes);
    }
    SetKind2ObjectOptionByteNarrowView((void *)object, option_byte);
    return object;
}
