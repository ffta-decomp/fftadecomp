#ifndef FFTA_MAP_MARKER_OBJECTS_H
#define FFTA_MAP_MARKER_OBJECTS_H
/* Preserve the existing source-local partial state views. */
struct MapMarkerUpdateStateView;
struct MapMarkerCreateStateView;
void UpdateMapMarkerObjectsAndPaletteCycle(struct MapMarkerUpdateStateView *state) __asm__("func_080BA66C");
struct MapMarkerCreateStateView *CreateMapMarkerObjectGroup(void) __asm__("func_080BA728");
#endif
