/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0800F308.c
 * Original SHA-256: 9112d947bded20d94536acf4881fa42cb8594a5f34de62abf58d3c8c1d49692a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target: complete [0x0800F308, 0x0800F480), 376 executable bytes. */
typedef struct {
    s16 x;
    s16 y;
} Point0800F308;

typedef struct {
    u16 start;
    u16 end;
} Range0800F308;

extern s32 func_0800DECC(const Point0800F308 *, u16, u16 *);
extern void func_0800DFB0(s16, s16, s16, s16, Range0800F308 *);
extern void func_0800E05C(s16, s16, s16, s16, Range0800F308 *);
extern s32 func_08141874(s32, s32);

void func_0800F308(const Point0800F308 *vertices, u16 count,
                  s16 x_offset, s16 y_offset, Range0800F308 *ranges,
                  u8 mode)
{
    u16 first;
    u8 direction = func_0800DECC(vertices, count, &first);
    s16 first_x = vertices[first].x;
    s16 first_y = vertices[first].y;
    s16 y_base = 0;
    s16 previous_x, previous_y;
    u16 i;

    if (mode == 0) {
        y_base = first_y;
        first_y = 0;
    }
    previous_x = first_x;
    previous_y = first_y;
    for (i = 1; i < count; i++) {
        u16 index = func_08141874((u16)(first + i), count);
        s16 x = x_offset + vertices[index].x;
        s16 y = y_offset + vertices[index].y - y_base;

        if (direction) {
            if (previous_y < y)
                func_0800E05C(previous_x, previous_y, x, y, ranges);
            else
                func_0800DFB0(previous_x, previous_y, x, y, ranges);
        } else {
            if (previous_y < y)
                func_0800DFB0(previous_x, previous_y, x, y, ranges);
            else
                func_0800E05C(previous_x, previous_y, x, y, ranges);
        }
        previous_x = x;
        previous_y = y;
    }
    if (direction) {
        if (previous_y < first_y)
            func_0800E05C(previous_x, previous_y, first_x, first_y, ranges);
        else
            func_0800DFB0(previous_x, previous_y, first_x, first_y, ranges);
    } else {
        if (previous_y < first_y)
            func_0800DFB0(previous_x, previous_y, first_x, first_y, ranges);
        else
            func_0800E05C(previous_x, previous_y, first_x, first_y, ranges);
    }
}
