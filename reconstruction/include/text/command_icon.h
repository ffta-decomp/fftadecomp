#ifndef FFTA_TEXT_COMMAND_ICON_H
#define FFTA_TEXT_COMMAND_ICON_H
#include "ffta/types.h"

/* Partial local views only. The global tile base and passed tilemap may
 * belong to different surface objects; keep the two reads distinct. */
typedef struct {
    u8 unknown_00[4];
    u8 *destination;
} TextIconCursorView;

typedef struct {
    u8 unknown_00[0x10];
    u8 *tiles;
    u16 *tilemap;
} TextIconSurfaceView;

void RenderTextCommandIcon(u8 code, TextIconCursorView *cursor, void *graphics, u8 width,
                   u8 x, u8 y, u16 base, u16 flags) __asm__("func_08016070");
#endif
