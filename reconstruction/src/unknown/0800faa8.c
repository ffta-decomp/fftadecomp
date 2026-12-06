/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800FAA8.c
 * Original SHA-256: 364b50b9ccbf22642711237737ba25cd8216f03341f5b2e6d5b61a859af1c6eb
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 left;
    u16 right;
} Scanline;

typedef struct {
    s16 x;
    s16 y;
    u8 type;
    u8 unknown_05;
    u16 flags;
    Scanline lines[160];
    u16 width;
    u16 height;
} RenderState;

typedef struct ScanlineTask ScanlineTask;

extern void func_0800F93C(RenderState *state, u16 *destination);
extern ScanlineTask *func_0800C3CC(
    void (*callback)(RenderState *, u16 *), u32 size, u32 type,
    u16 *destination);
extern RenderState *func_0800C614(ScanlineTask *task);
extern void func_08010058(void *object, u16 first, u8 count,
                         u8 start, u8 end);
extern void func_0800EA0C(s32 x, s32 y, u16 width, u16 height,
                         Scanline *lines, u32 mode);

static inline void render_object(ScanlineTask *task)
{
    RenderState *state = func_0800C614(task);

    func_08010058(task, 0, 160, 245, 250);
    func_0800EA0C(state->x, state->y, state->width, state->height,
                  state->lines, 1);
}

/* Complete [0x0800FAA8, 0x0800FB68), 192 bytes. */
ScanlineTask *func_0800FAA8(u8 window, u16 x, u16 y, u16 width, u16 height)
{
    ScanlineTask *task = func_0800C3CC(func_0800F93C, 0x298, 2,
                                    (u16 *)0x04000040 + window);
    RenderState *state = func_0800C614(task);

    state->x = x;
    state->y = y;
    state->type = 2;
    state->width = width;
    state->height = height;
    render_object(task);
    return task;
}
