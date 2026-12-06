/* Upstream reuse/adaptation: shubshub/fftadecomp, aac1e1343862fc1cfc96148120ca2c6e1336334b,
 * Parked/080DAAC4/080DAAC4.c; original author attribution retained in provenance.json.
 * Adaptation: exported function name only; fixed-address helper bindings separate.
 */
#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080DAAC4/080DAAC4.c; original notices retained, no additional license grant. */

// Complete [0x080DAAC4, 0x080DAB84): 192 bytes, 96 instructions.
// Build a square of the given radius rotated by angle, centred on (x, y),
// and draw its outline with func_080DA77C.

enum { SQUARE_VERTEX_COUNT = 4, ROTATION_FRACTION_BITS = 8 };

struct Point080DAAC4 {
    u16 x;
    u16 y;
};

typedef struct {
    u32 unknown_00;
    void *object;
} Payload080DAAC4;

extern Payload080DAAC4 *GetOutlineTaskPayload(void *task) __asm__("func_08005BFC");
extern void *GetScanlineTransferPayload(void *object) __asm__("func_0800C614");
extern s16 ReadAngleCosine(u8 angle) __asm__("func_08007A60");
extern s16 ReadAngleSine(u8 angle) __asm__("func_08007A4C");
extern void DrawClosedPolygonOutline(const struct Point080DAAC4 *points, u16 count,
                          void *context) __asm__("func_080DA77C");

static inline int offset_coordinate(s16 origin, u16 value)
{
    return origin + value;
}

void DrawRotatedSquareOutline(void *task, u16 x, u16 y, u16 radius, u8 angle) __asm__("RemainingBand43_000DAAC4");

void DrawRotatedSquareOutline(void *task, u16 x, u16 y, u16 radius, u8 angle)
{
    struct Point080DAAC4 points[SQUARE_VERTEX_COUNT];
    void *context = GetScanlineTransferPayload(GetOutlineTaskPayload(task)->object);
    u8 i;

    points[0].x = (ReadAngleCosine(angle) * radius) >> ROTATION_FRACTION_BITS;
    points[0].y = (ReadAngleSine(angle) * radius) >> ROTATION_FRACTION_BITS;
    points[2].x = -points[0].x;
    points[2].y = -points[0].y;
    points[1].x = -points[0].y;
    points[1].y = points[0].x;
    points[3].x = -points[1].x;
    points[3].y = -points[1].y;

    for (i = 0; i < SQUARE_VERTEX_COUNT; i++) {
        points[i].x = offset_coordinate(x, points[i].x);
        points[i].y = offset_coordinate(y, points[i].y);
    }

    DrawClosedPolygonOutline(points, SQUARE_VERTEX_COUNT, context);
}
