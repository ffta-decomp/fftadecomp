typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct WindowTask;

struct ScanlineRamp {
    volatile u16 value;
    u16 ticksRemaining;
    u16 error;
    u16 direction;
    u16 period;
    u16 distance;
};

extern void DrawBaseWindow(struct WindowTask *, s32, s32, u32, u32);
extern volatile u8 *GetWindowScanlines(struct WindowTask *);
extern void ResetScanlineRamp(struct ScanlineRamp *, s32, s32, s32);
extern void AdvanceScanlineRamp(struct ScanlineRamp *);

/* The preliminary byte read and each H0 sample are separate observations. */
#define EXPAND_EDGE(pair, lane)                                         \
    do {                                                                \
        register u32 edge __asm__("r0") = (pair)[lane];                  \
        register u32 delta __asm__("r1");                                \
        u32 sum;                                                         \
        __asm__("" : "+l"(edge));                                       \
        delta = ramp.value;                                              \
        __asm__("" : "+l"(delta));                                      \
        edge += delta;                                                   \
        __asm__("" : "+l"(edge));                                       \
        sum = (u16)edge;                                                 \
        if ((s16)sum > 240)                                             \
            sum = 240;                                                  \
        (void)(pair)[lane];                                             \
        (pair)[lane] = (u8)sum;                                          \
    } while (0)

#define CONTRACT_EDGE(pair, lane)                                       \
    do {                                                                \
        u32 edge = (pair)[lane];                                        \
        u32 delta = ramp.value;                                         \
        u32 difference = (u16)(edge - delta);                           \
        if ((s16)difference < 0)                                        \
            difference = 0;                                             \
        (void)(pair)[lane];                                             \
        (pair)[lane] = (u8)difference;                                   \
    } while (0)

void DistortWindowScanlinePairs(struct WindowTask *task, u32 rawX, u32 rawY,
                               u32 rawWidth, u32 rawRows, u32 rawDelta)
    __asm__("RemainingBand43_0011435C");
void DistortWindowScanlinePairs(struct WindowTask *task, u32 rawX, u32 rawY,
                               u32 rawWidth, u32 rawRows, u32 rawDelta)
{
    u32 width = (u16)rawWidth;
    u32 rows = (u16)rawRows;
    u32 initialDelta = (u16)rawDelta;
    register s32 centerX __asm__("r1");
    s32 centerY;
    struct ScanlineRamp ramp;
    register volatile u8 *buffer __asm__("r3");
    volatile u8 * volatile savedBuffer;
    register u32 initialPackedRow __asm__("r5");
    u32 packedRow;
    u32 row;

    centerX = (s16)rawX;
    __asm__("" : "+l"(centerX));
    centerY = (s16)rawY;
    DrawBaseWindow(task, centerX, centerY, width, rows);
    ResetScanlineRamp(&ramp, (s16)initialDelta, 0, (s16)rows);
    buffer = GetWindowScanlines(task);
    __asm__("" : "+l"(buffer));

    initialPackedRow = (rows - 1u) << 16;
    __asm__("" : "+l"(initialPackedRow));
    row = initialPackedRow >> 16;
    if ((s32)initialPackedRow < 0)
        return;

    do {
        register u32 shiftedIndex __asm__("r1");
        register u32 loopPackedRow __asm__("r5");
        register u32 decrement __asm__("r1");
        register u32 nextPackedRow __asm__("r0");
        s32 above, below;
        register struct ScanlineRamp *stepRamp __asm__("r0");

        stepRamp = &ramp;
        __asm__("" : "+l"(stepRamp));
        savedBuffer = buffer;
        AdvanceScanlineRamp(stepRamp);
        shiftedIndex = row << 16;
        __asm__("" : "+l"(shiftedIndex));
        above = centerY - ((s32)shiftedIndex >> 16);
        loopPackedRow = shiftedIndex;
        __asm__("" : "+l"(loopPackedRow));
        buffer = savedBuffer;
        __asm__("" : "+l"(buffer));
        if (above >= 0) {
            volatile u8 *pair = (volatile u8 *)(((u32)above << 1) + (u32)buffer);
            EXPAND_EDGE(pair, 1);
            EXPAND_EDGE(pair, 0);
        }
        below = centerY + ((s32)loopPackedRow >> 16);
        if (below <= 159) {
            volatile u8 *pair = (volatile u8 *)(((u32)below << 1) + (u32)buffer);
            CONTRACT_EDGE(pair, 1);
            CONTRACT_EDGE(pair, 0);
        }
        decrement = 0xffff0000u;
        __asm__("" : "+l"(decrement));
        nextPackedRow = loopPackedRow + decrement;
        __asm__("" : "+l"(nextPackedRow));
        packedRow = nextPackedRow;
        row = packedRow >> 16;
    } while ((s32)packedRow >= 0);
}
