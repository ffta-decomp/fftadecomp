#include "graphics/map_marker_objects.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080BA66C.c
 * Original SHA-256: 3eceae158e3df9948aea6ae71ecb592574f36b7a5f27db7773c741e7bb52493b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

typedef struct MapMarkerUpdateNodeView {
    void *object;
    u8 active;
    u8 column;
    u8 row;
    u8 height;
    struct MapMarkerUpdateNodeView *next;
} MapMarkerUpdateNodeView;

typedef struct MapMarkerUpdateStateView {
    MapMarkerUpdateNodeView *head;
    u8 unknown_04[0x9C];
    s8 counter;
} MapMarkerUpdateStateView;

extern u16 MarkerPaletteCycleColors[] __asm__("data_03003BA4");
extern void (*MarkerPaletteCopyCallbackView)(void *destination, const void *source, u32 length) __asm__("data_0836D4BC");
extern void UpdateMarkerObjectCoordinates(void *object, u32 x, u32 y, u32 z) __asm__("func_0808EFCC");

/* A separate view from the creator's 164-byte object-entry array. Keep the
 * signed byte counter, the seven-color rotation and both coordinate scales. */
enum {
    MARKER_PALETTE_ROTATION_TICK_LIMIT = 5,
    MARKER_PALETTE_ROTATION_COPY_BYTES = 12,
    MARKER_PALETTE_LAST_COLOR = 6,
    MAP_MARKER_CELL_UNITS = 32,
    MAP_MARKER_CELL_CENTER = 16,
    MAP_MARKER_HEIGHT_UNITS = 16
};

/* 0x080BA66C: 100 bytes; rotate the values periodically and update active nodes. */

void UpdateMapMarkerObjectsAndPaletteCycle(MapMarkerUpdateStateView *state)
{
    MapMarkerUpdateNodeView *node;

    if (++state->counter > MARKER_PALETTE_ROTATION_TICK_LIMIT) {
        u16 *values = MarkerPaletteCycleColors;
        u16 first_color = values[0];

        MarkerPaletteCopyCallbackView(values, values + 1, MARKER_PALETTE_ROTATION_COPY_BYTES);
        values[MARKER_PALETTE_LAST_COLOR] = first_color;
        state->counter = 0;
    }
    for (node = state->head; node; node = node->next) {
        if (node->active)
            UpdateMarkerObjectCoordinates(node->object, node->column * MAP_MARKER_CELL_UNITS + MAP_MARKER_CELL_CENTER,
                          node->height * MAP_MARKER_HEIGHT_UNITS, node->row * MAP_MARKER_CELL_UNITS + MAP_MARKER_CELL_CENTER);
    }
}
