#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0800D090.c; SHA256 9c846d638ddb4b4fa3652d6970d6e3d6f817bfb40b22e25b67443702e1f2f834; original notices retained. */

/* Complete [0x0800D090, 0x0800D168), 216 bytes.
 * Starts the affine scanline effect on BG2 or BG3 in mode 2:
 * an ellipse, with line offsets. Nothing in this ROM calls it
 * (see its entry in config/stack_index_premises.json). */

enum {
    AFFINE_SCANLINE_COUNT = 160,
    AFFINE_FIRST_BACKGROUND = 2,
    AFFINE_RESULT_ROW_BYTES = 16,
    AFFINE_UNIT_SCALE = 0x100,
    AFFINE_TEXEL_ONE = 256,
    AFFINE_SCANLINE_UNIFORM = 0,
    AFFINE_SCANLINE_CIRCLE = 1,
    AFFINE_SCANLINE_ELLIPSE = 2,
    AFFINE_SCANLINE_DIAMOND = 3,
};

struct BgAffineSrc {
    s32 texX;
    s32 texY;
    s16 scrX;
    s16 scrY;
    s16 sx;
    s16 sy;
    u16 alpha;
};

/* The payload of the affine scanline task, read every frame by func_0800D3BC. */
typedef struct {
    u16 mode;
    s16 screen_x;
    s16 screen_y;
    s16 offset_x;
    s16 offset_y;
    u8 unknown_0A[2];
    struct BgAffineSrc src;
    struct BgAffineSrc line;
    u16 radius_x;
    u16 radius_y;
    s16 line_offset_y[AFFINE_SCANLINE_COUNT];
    s16 line_scale_x[AFFINE_SCANLINE_COUNT];
} AffineWave;

/* BG2PA and BG3PA: only BG2 and BG3 have affine registers. */
typedef struct {
    u16 *bg[2];
} AffineRegisters;

typedef void (*ObjectCallback)(void *state, u16 *destination);
typedef struct ScanlineTask ScanlineTask;
struct Object0800C614;

extern const AffineRegisters AffineBackgroundRegisters __asm__("data_08149820");
extern void RenderAffineWaveScanlines(void *state, u16 *destination) __asm__("func_0800D3BC");
extern ScanlineTask *CreateBufferedScanlineTransfer(ObjectCallback callback, u16 payload_bytes,
                                   u16 element_size, u16 *destination) __asm__("func_0800C3CC");
extern void *GetScanlineTransferPayload(const struct Object0800C614 *object) __asm__("func_0800C614");
extern void BuildEllipticAffineScanlineProfile(AffineWave *wave, u8 make_offsets) __asm__("func_0800CAF0");

void *CreateEllipticAffineScanlineTransfer(u8 bg, u16 x, u16 y, u16 radius_x, u16 radius_y,
                    u16 offset_x, u16 offset_y) __asm__("func_0800D090");

void *CreateEllipticAffineScanlineTransfer(u8 bg, u16 x, u16 y, u16 radius_x, u16 radius_y,
                    u16 offset_x, u16 offset_y)
{
    AffineRegisters registers = AffineBackgroundRegisters;
    void *task = CreateBufferedScanlineTransfer(RenderAffineWaveScanlines, sizeof(AffineWave), AFFINE_RESULT_ROW_BYTES,
                               registers.bg[bg - AFFINE_FIRST_BACKGROUND]);
    AffineWave *wave = GetScanlineTransferPayload(task);
    s32 x0;
    s32 y0;
    s32 dx;
    s32 dy;

    wave->mode = AFFINE_SCANLINE_ELLIPSE;
    wave->screen_x = x;
    wave->screen_y = y;
    wave->offset_x = offset_x;
    wave->offset_y = offset_y;
    x0 = (s16)x;
    wave->src.texX = x0 * AFFINE_TEXEL_ONE;
    y0 = (s16)y;
    wave->src.texY = y0 * AFFINE_TEXEL_ONE;
    dx = (s16)offset_x;
    wave->src.scrX = x0 + dx;
    dy = (s16)offset_y;
    wave->src.scrY = y0 + dy;
    wave->src.sx = AFFINE_UNIT_SCALE;
    wave->src.sy = AFFINE_UNIT_SCALE;
    wave->line.texX = x0 * AFFINE_TEXEL_ONE;
    wave->line.texY = y0 * AFFINE_TEXEL_ONE;
    wave->line.scrX = x0 + dx;
    wave->line.scrY = y0 + dy;
    wave->line.sx = AFFINE_UNIT_SCALE;
    wave->line.sy = AFFINE_UNIT_SCALE;
    wave->radius_x = radius_x;
    wave->radius_y = radius_y;
    BuildEllipticAffineScanlineProfile(wave, 1);
    return task;
}
