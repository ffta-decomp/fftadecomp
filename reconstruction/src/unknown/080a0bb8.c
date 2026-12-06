#define ADDRESS_0836D4B8 0x0836d4b8
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed long long s64;

typedef struct MotionCurve {
    s64 times[3];
    s64 heights[3];
    u8 coefficients[40];
} MotionCurve;

typedef struct Motion {
    u8 unknown00[40];
    s16 startX;
    s16 startY;
    s16 startZ;
    u8 unknown2E[2];
    s16 endX;
    s16 endY;
    s16 endZ;
    u8 unknown36[10];
    s16 heights[2];
    s16 horizontalHalf;
    s16 travel;
    s16 count;
    u8 unknown4A[6];
    int velocityX[2];
    int velocityZ[2];
    u8 unknown60[24];
    MotionCurve curves[3];
} Motion;

typedef void (*MotionInitializer)(void *object, u32 bytes);
extern void RetailCall_080a0854(Motion *motion,
    s16 startX, s16 startY, s16 startZ,
    s16 endX, s16 endY, s16 endZ,
    s16 limit, int keepEndHeight, int reversed);
extern void RetailCall_080a09bc(Motion *motion, int speed);
extern void RetailCall_08008480(int count, const s64 *times,
    const s64 *heights, s64 *coefficients, s64 *workspace);

typedef char MotionHasOriginalSize[sizeof(Motion) == 384 ? 1 : -1];
typedef char CurveHasOriginalStride[sizeof(MotionCurve) == 88 ? 1 : -1];

void CoreFrontier_000A0BB8(Motion *motion,
    u16 startX, u16 startY, u16 startZ,
    u16 endX, u16 endY, u16 endZ,
    u16 limit, u16 speed, int reversed, int keepEndHeight)
{
    /* Original contiguous 64-byte workspace, reused for each three-knot fit. */
    s64 workspace[8];
    int i;
    int saved;

    (*(MotionInitializer const *)ADDRESS_0836D4B8)(motion, 384);
    if (reversed == 0) {
        RetailCall_080a0854(motion,
            (s16)startX, (s16)startY, (s16)startZ,
            (s16)endX, (s16)endY, (s16)endZ,
            (s16)limit, keepEndHeight, reversed);
    } else {
        RetailCall_080a0854(motion,
            (s16)endX, (s16)endY, (s16)endZ,
            (s16)startX, (s16)startY, (s16)startZ,
            (s16)limit, keepEndHeight, 1);
        saved = motion->startX;
        motion->startX = motion->endX;
        motion->endX = saved;
        saved = motion->startY;
        motion->startY = motion->endY;
        motion->endY = saved;
        saved = motion->startZ;
        motion->startZ = motion->endZ;
        motion->endZ = saved;
    }
    RetailCall_080a09bc(motion, (s16)speed);
    for (i = 0; i < motion->count; i++) {
        MotionCurve *curve = &motion->curves[i];
        RetailCall_08008480(3, curve->times, curve->heights,
            (s64 *)curve->coefficients, workspace);
    }
}
