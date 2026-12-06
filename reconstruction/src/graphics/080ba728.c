#include "graphics/map_marker_objects.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080BA728.c
 * Original SHA-256: bf005aca3df08d726493cef0388dd727d42196539a6f481d2f3b95cf668eb44c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

/* These are the creation site's original partial entry/state views.
 * RAM callback bodies are not inferred from their argument values. */
enum {
    MAP_MARKER_OBJECT_COUNT = 13,
    MARKER_WORK_INITIAL_SIGNED_VALUE = -127,
    MARKER_WORK_CONFIGURATION_VALUE = 10,
    MARKER_PALETTE_RESOURCE_INDEX = 4,
    MARKER_PALETTE_COLOR2_BYTE_OFFSET = 4,
    MARKER_PALETTE_CYCLE_BYTES = 14
};

/* 080BA728 .. 080BA7D8: 176 bytes. */
typedef struct {
    void *object;
    u32 unknown_04;
    u32 unknown_08;
} MapMarkerCreationEntryView;

typedef struct MapMarkerCreateStateView {
    u32 unknown_00;
    MapMarkerCreationEntryView entries[MAP_MARKER_OBJECT_COUNT];
    u32 unknown_A0;
} MapMarkerCreateStateView;

extern void (*MarkerStateInitializers[])(void *, u32) __asm__("g_callbacks_0836D4B8");
extern void (*MarkerWorkSignedValueCallbacks[])(void *, s32) __asm__("data_08394040");
extern void (*MarkerWorkResourceCallbacks[])(void *, const void *) __asm__("data_08394038");
extern void (*MarkerWorkConfigurationCallbacks[])(void *, s32, s32, s32, s32, s32) __asm__("data_08394034");
extern void (*MarkerPaletteCopyCallbacks[])(void *, const void *, u32) __asm__("data_0836D4BC");
extern const u8 MarkerWorkResource[] __asm__("data_0839168C");
extern u8 MarkerPaletteCycleBytes[] __asm__("data_03003BA4");
extern MapMarkerCreateStateView *AllocateMarkerStateTypedResultView(u32) __asm__("func_08022840");
extern void *CreateMarkerWorkObject(void) __asm__("func_0808F79C");
extern const u8 *GetMarkerPaletteSignedWideIndexView(s32) __asm__("func_080CBABC");


MapMarkerCreateStateView *CreateMapMarkerObjectGroup(void)
{
    MapMarkerCreateStateView *state = AllocateMarkerStateTypedResultView(sizeof(MapMarkerCreateStateView));
    s32 index;

    MarkerStateInitializers[0](state, sizeof(*state));
    for (index = 0; index < MAP_MARKER_OBJECT_COUNT; index++) {
        state->entries[index].object = CreateMarkerWorkObject();
        MarkerWorkSignedValueCallbacks[0](state->entries[index].object, MARKER_WORK_INITIAL_SIGNED_VALUE);
        MarkerWorkResourceCallbacks[0](state->entries[index].object, MarkerWorkResource);
        MarkerWorkConfigurationCallbacks[0](state->entries[index].object, 0, 0, 0, 0, MARKER_WORK_CONFIGURATION_VALUE);
    }
    MarkerPaletteCopyCallbacks[0](MarkerPaletteCycleBytes, GetMarkerPaletteSignedWideIndexView(MARKER_PALETTE_RESOURCE_INDEX) + MARKER_PALETTE_COLOR2_BYTE_OFFSET, MARKER_PALETTE_CYCLE_BYTES);
    return state;
}
