#include "graphics/camera_bounds_request.h"
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef union ProjectedCameraBoundsView {
    struct {
        s16 left, top, right, bottom;
    } lane;
    u32 word[2];
} ProjectedCameraBoundsView;

extern const ProjectedCameraBoundsView CameraOuterViewportBounds __asm__("defaultViewport");
extern const ProjectedCameraBoundsView CameraInnerViewportBounds __asm__("alternateViewport");
extern void ProjectMapRecordUnsignedOutputsView(void *subject, u16 *outX, u16 *outY) __asm__("ProjectSubjectViewport");
extern int TestBoundsAndRequestCameraAdjustmentWideModeView(const ProjectedCameraBoundsView *bounds, const ProjectedCameraBoundsView *base,
                              unsigned mode, const ProjectedCameraBoundsView *alternate) __asm__("KeepRectInViewport");
extern unsigned int TestPositionAndRequestCameraAdjustmentWideResultView(const void *subject, const ProjectedCameraBoundsView *base,
                                          unsigned mode, const ProjectedCameraBoundsView *alternate) __asm__("KeepSubjectInViewport");

/* The outer rectangle decides whether to request movement; the inner
 * rectangle supplies the target margins. Keep the two automatic ROM copies.
 * Position objects use their helper's -32 top bound; map records use +/-8. */
enum {
    REQUEST_CAMERA_IF_OUTSIDE = 1,
    MAP_RECORD_HALF_WIDTH = 16,
    MAP_RECORD_HALF_HEIGHT = 8
};

void RequestCameraAdjustmentForPositionOrMapRecord(void *map_record, const void *position)
{
    u16 x, y;
    ProjectedCameraBoundsView base, alternate;
    base = CameraOuterViewportBounds;
    alternate = CameraInnerViewportBounds;
    if (position != 0) {
        TestPositionAndRequestCameraAdjustmentWideResultView(position, &base, REQUEST_CAMERA_IF_OUTSIDE, &alternate);
    } else {
        ProjectedCameraBoundsView bounds;
        u32 ySample;

        ProjectMapRecordUnsignedOutputsView(map_record, &x, &y);
        bounds.lane.left = *(u16 *)&x - MAP_RECORD_HALF_WIDTH;
        bounds.lane.right = *(u16 *)&x + MAP_RECORD_HALF_WIDTH;
        ySample = y;
        bounds.lane.top = ySample - MAP_RECORD_HALF_HEIGHT;
        bounds.lane.bottom = ySample + MAP_RECORD_HALF_HEIGHT;
        TestBoundsAndRequestCameraAdjustmentWideModeView(&bounds, &base, REQUEST_CAMERA_IF_OUTSIDE, &alternate);
    }
}
