/* Retained worker5 SUPPORT370-8A268 C01 reconstruction, worker6 continuation.
 * Entire original442B; no credit from declarations or retained body baseline. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct DisplayBufferRecord {
    u8 active;
    u8 unknown01;
    u8 control;
    u8 paletteBits;
    u8 state04, state05;
    u8 unknown06[6];
    u16 tileOrigin;
    u8 unknown0E[2];
    const u8 *firstResource, *secondResource;
    u16 *firstPlane, *secondPlane;
    u16 *firstOverlay, *secondOverlay;
    u8 planeWidth, planeHeight;
    u8 unknown2A[6];
    u8 left, top, right, bottom;
    u8 secondX, secondY, secondWidth, secondHeight;
    u8 unknown38[20];
} DisplayBufferRecord;

typedef char DisplayBufferRecordSize[sizeof(DisplayBufferRecord) == 76 ? 1 : -1];

extern DisplayBufferRecord data_030009E0[];
extern void func_0814186C(const void *source, void *destination, u32 control);

#define CPUSET_FIXED_SOURCE 0x01000000u

DisplayBufferRecord *CoreRegion_0008A268(
    s32 index, u8 palette, const u8 *firstResource, const u8 *secondResource,
    u16 *firstPlane, u16 *secondPlane, u16 *firstOverlay, u16 *secondOverlay,
    u8 left, u8 top, u8 width, u8 height, u8 secondX, u8 secondY,
    u8 secondWidth, u8 secondHeight, u8 planeWidth, u8 planeHeight)
{
    u32 baseAddress = (u32)data_030009E0;
    DisplayBufferRecord *record =
        (DisplayBufferRecord *)(baseAddress + (u32)index * sizeof(DisplayBufferRecord));
    u32 control;
    u32 rawByte;
    u32 paletteFlags, shiftedPalette;
    u32 rightWorking;
    s32 signedLeft, signedTop;
    u16 firstZero, secondZero;

    record->active = 0;
    rawByte = record->control;
    control = ~7u;
    control &= rawByte;
    control &= ~8u;
    control &= ~0x70u;
    record->control = control;
    record->state04 = 0;
    record->state05 = 0;
    rawByte = record->paletteBits;
    paletteFlags = ~14u;
    paletteFlags &= rawByte;
    shiftedPalette = (u32)palette << 4;
    paletteFlags &= 15;
    record->paletteBits = paletteFlags | shiftedPalette;
    data_030009E0[index].firstResource = firstResource;
    data_030009E0[index].secondResource = secondResource;
    data_030009E0[index].firstPlane = firstPlane;
    data_030009E0[index].secondPlane = secondPlane;
    data_030009E0[index].firstOverlay = firstOverlay;
    data_030009E0[index].secondOverlay = secondOverlay;
    record->left = left;
    record->top = top;
    rightWorking = (u32)left + width;
    record->right = rightWorking;
    record->bottom = (u8)top + (u8)height;
    record->secondX = secondX;
    record->secondY = secondY;
    record->secondWidth = secondWidth;
    record->secondHeight = secondHeight;
    record->planeWidth = planeWidth;
    record->planeHeight = planeHeight;

    if (index > 1) {
        u32 planeFill;
        firstZero = 0;
        planeFill = ((u8)planeWidth * (u8)planeHeight) | CPUSET_FIXED_SOURCE;
        func_0814186C(&firstZero, secondPlane, planeFill);
        secondZero = 0;
        func_0814186C(&secondZero, firstPlane, planeFill);
    }

    if (secondOverlay == 0) {
        record->tileOrigin = 0;
    } else {
        u32 overlayFill;
        signedLeft = (s8)record->left;
        signedTop = (s8)record->top;
        record->tileOrigin = signedLeft + 32 * signedTop;
        secondZero = 0;
        overlayFill = ((u8)width * (u8)height) | CPUSET_FIXED_SOURCE;
        func_0814186C(&secondZero, secondOverlay, overlayFill);
        firstZero = 0;
        func_0814186C(&firstZero, firstOverlay, overlayFill);
    }
    return record;
}

