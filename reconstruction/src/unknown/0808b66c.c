/* func_0808B66C: [0x0808B66C, 0x0808B758), 236 bytes, 114 instructions.
 * Fills each listed tile run or rectangle of a panel with ascending tile ids,
 * offset by a caller-supplied column and row.  A dimensions byte with bit 7
 * clear is a one-row width; otherwise it packs the width in bits 0-3 and the
 * height in bits 4-6.
 */
#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0808B66C.c; SHA256 c3e1d2210e630ad6b20e3a75bb21f2a6e6ee4fe686525df092b1a73d8f3d6683; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct {
    u8 x;
    u8 y;
    u8 palette;
    u8 dimensions;
    u16 tile;
    u8 unknown_06[2];
} Rectangle0808B66C;

typedef struct {
    u16 count;
    u8 unknown_02[2];
    const Rectangle0808B66C *rectangles;
} List0808B66C;

typedef struct {
    u8 unknown_00[0x1c];
    u16 *tiles;
    u8 unknown_20[8];
    u8 width;
    u8 unknown_29[0x23];
} Panel0808B66C;

extern Panel0808B66C data_030009E0[];

void func_0808B66C(u32 index, const List0808B66C *list, s32 x, s32 y)
{
    s32 i;

    for (i = 0; i < list->count; i++) {
        u16 width;
        u16 height;
        u16 tile;
        u16 *destination;
        u16 row;

        if ((s8)list->rectangles[i].dimensions >= 0) {
            width = list->rectangles[i].dimensions;
            height = 1;
        } else {
            width = list->rectangles[i].dimensions & 0x0f;
            height = (list->rectangles[i].dimensions & 0x70) >> 4;
        }

        tile = (list->rectangles[i].palette << 12) | list->rectangles[i].tile;
        destination = data_030009E0[index].tiles;
        destination += list->rectangles[i].x + x;
        destination += (list->rectangles[i].y + y) * data_030009E0[index].width;
        for (row = 0; row < height; row++) {
            u16 column;

            for (column = 0; column < width; column++)
                destination[column] = tile + column;
            destination += data_030009E0[index].width;
        }
    }
}
