// func_080E9BDC: complete [0x080E9BDC, 0x080E9E28), 588 bytes.
// A phased BG2 affine zoom effect: it wraps the target object in a child task,
// enables the affine layer, then steps two interpolated scales through a
// keyframe table and feeds them to BgAffineSet every frame.
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Source reuse: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, src/080E9BDC.c; original notices retained, no additional license grant. */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/control_flags.h"

typedef struct {
    s16 value;
    u8 unknown_02[10];
} Bg2AffineRampView;

struct BgAffineSrc {
    s32 texX;
    s32 texY;
    s16 scrX;
    s16 scrY;
    s16 sx;
    s16 sy;
    u16 alpha;
};

struct BgAffineDst {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 dx;
    s32 dy;
};

typedef struct {
    u8 frame;
    u8 duration;
    u16 scale_x;
    u16 scale_y;
    u8 unknown_06[2];
} Bg2AffineKeyframeView;

typedef struct Bg2AffineZoomDescriptorView {
    u16 phase;
    u8 unknown_02[2];
    void *wrapper;
    u8 unknown_08[12];
    u16 selector;
} Bg2AffineZoomDescriptorView;

typedef struct Bg2AffineZoomPayloadView {
    u8 selector;
    u8 keyframe;
    u16 timer;
    u8 unknown_04[2];
    s16 x;
    s16 y;
    u8 unknown_0A[2];
    void *object;
    void *wrapper;
    Bg2AffineRampView scale_x;
    Bg2AffineRampView scale_y;
    Bg2AffineRampView angle;
    struct BgAffineSrc affine;
    void *object_task;
} Bg2AffineZoomPayloadView;

/* These two byte-array views request only the observed VRAM addresses. */
extern u8 Bg2AffineObjectSourceBytes[] __asm__("g_vram_0600F9C0");
extern u8 Bg2AffineScreenMapBytes[] __asm__("g_vram_06005800");
enum { BG2_AFFINE_CHARACTER_BASE_PACKED_ADDRESS = 0x0600C000 };

extern const Bg2AffineKeyframeView Bg2AffineKeyframes0[] __asm__("data_08398830");
extern const Bg2AffineKeyframeView Bg2AffineKeyframes1[] __asm__("data_08398858");

extern void *ReadOptionalBg2ObjectCellMutableView(void *wrapper) __asm__("func_080DD4C4");
extern void *CreateBg2ObjectLayerTask(void *object, u8 first, u8 second, u8 mode,
                          void *source, void *destination, void *parent) __asm__("func_080DC1E8");
extern void ProjectBg2AffineObjectPositionMutableView(void *object, s16 *x, s16 *y) __asm__("func_080DBDC8");
extern void *PollAndReleaseBg2ObjectLayerTask(void *task) __asm__("func_080DBA5C");
extern u32 EncodeBg2ScreenBaseWideResultView(u32 packed) __asm__("func_08003A74");
extern u32 EncodeBg2CharacterBase(u32 packed) __asm__("func_08003A80");
extern void SetBg2ControlShadow(u16 control, u8 layer) __asm__("func_080034B8");
extern u16 ReadBg2DisplayLayerMask(u8 layer) __asm__("func_080035A8");
extern void MergeBgAffineDisplayMode(u8 value) __asm__("func_08003620");
extern u16 ReadBg2AffineObjectCode(void *object) __asm__("func_080DD6E0");
extern void BuildBgAffineParametersSignedCountView(const struct BgAffineSrc *src,
                          struct BgAffineDst *dst, s32 count) __asm__("func_08141864");
extern void WriteBgAffineDisplayShadowByteBankView(const struct BgAffineDst *dst, u8 layer) __asm__("func_080032F8");
extern u8 ReadBg2WrapperFlag7ByteView(void *wrapper) __asm__("func_080DD580");
extern void InitializeBg2AffineRampNarrowView(Bg2AffineRampView *state, s16 start, s16 end,
                          u8 duration) __asm__("func_080E0608");
extern u8 IsBg2AffineRampCompleteByteView(Bg2AffineRampView *state) __asm__("func_080E0690");
extern void AdvanceBg2AffineRamp(Bg2AffineRampView *state) __asm__("func_080E064C");

static inline void ApplyBg2AffineKeyframe(Bg2AffineZoomPayloadView *payload,
                                          const Bg2AffineKeyframeView *table)
{
    if (table[payload->keyframe].frame == payload->timer) {
        if (payload->scale_x.value != table[payload->keyframe].scale_x)
            InitializeBg2AffineRampNarrowView(&payload->scale_x, payload->scale_x.value,
                          table[payload->keyframe].scale_x,
                          table[payload->keyframe].duration);
        if (payload->scale_y.value != table[payload->keyframe].scale_y)
            InitializeBg2AffineRampNarrowView(&payload->scale_y, payload->scale_y.value,
                          table[payload->keyframe].scale_y,
                          table[payload->keyframe].duration);
        payload->keyframe++;
    }
}

u32 RunBg2AffineZoomEffectTask(void *task, Bg2AffineZoomDescriptorView *descriptor,
                  Bg2AffineZoomPayloadView *payload) __asm__("func_080E9BDC");

u32 RunBg2AffineZoomEffectTask(void *task, Bg2AffineZoomDescriptorView *descriptor,
                  Bg2AffineZoomPayloadView *payload)
{
    switch (descriptor->phase) {
    case 0:
        payload->selector = descriptor->selector;
        payload->wrapper = descriptor->wrapper;
        break;
    case 1:
        g_control_flags_03000940.display &= ~ReadBg2DisplayLayerMask(2);
        MergeBgAffineDisplayMode(0);
        break;
    case 0x100:
        payload->object = ReadOptionalBg2ObjectCellMutableView(payload->wrapper);
        payload->object_task = CreateBg2ObjectLayerTask(payload->object, 1, 0, 6,
            Bg2AffineObjectSourceBytes, Bg2AffineScreenMapBytes, task);
        ProjectBg2AffineObjectPositionMutableView(payload->object, &payload->x, &payload->y);
        payload->timer = 20;
        descriptor->phase++;
        break;
    case 0x101: {
        struct BgAffineDst dst;
        u32 control;

        if (payload->timer != 0)
            payload->timer--;
        payload->object_task = PollAndReleaseBg2ObjectLayerTask(payload->object_task);
        if (payload->object_task != 0)
            break;
        if (payload->timer != 0)
            break;
        control = EncodeBg2ScreenBaseWideResultView((u32)Bg2AffineScreenMapBytes);
        SetBg2ControlShadow((u16)EncodeBg2CharacterBase(BG2_AFFINE_CHARACTER_BASE_PACKED_ADDRESS) | 0x4000 | control | 0x80, 2);
        g_control_flags_03000940.display |= ReadBg2DisplayLayerMask(2);
        MergeBgAffineDisplayMode(1);
        payload->affine.texX = 0x1000;
        payload->affine.texY = 0x3000;
        if (ReadBg2AffineObjectCode(payload->object) == 0x51)
            payload->affine.texY = 0x2C00;
        payload->affine.scrX = payload->x;
        payload->affine.scrY = payload->y;
        payload->affine.sx = 0x100;
        payload->affine.sy = 0x100;
        payload->affine.alpha = 0;
        BuildBgAffineParametersSignedCountView(&payload->affine, &dst, 1);
        WriteBgAffineDisplayShadowByteBankView(&dst, 2);
        payload->timer = 60;
        descriptor->phase++;
        break;
    }
    case 0x102:
        if (--payload->timer != 0)
            break;
        payload->scale_x.value = 0x100;
        payload->scale_y.value = 0x100;
        payload->angle.value = 0;
        if (ReadBg2WrapperFlag7ByteView(payload->wrapper) != 0)
            descriptor->phase++;
        else
            descriptor->phase = 2;
        break;
    case 0x103: {
        struct BgAffineDst dst;

        if (payload->selector == 0)
            ApplyBg2AffineKeyframe(payload, Bg2AffineKeyframes0);
        else
            ApplyBg2AffineKeyframe(payload, Bg2AffineKeyframes1);
        if (!IsBg2AffineRampCompleteByteView(&payload->scale_x)) {
            AdvanceBg2AffineRamp(&payload->scale_x);
            payload->affine.sx = payload->scale_x.value;
        }
        if (!IsBg2AffineRampCompleteByteView(&payload->scale_y)) {
            AdvanceBg2AffineRamp(&payload->scale_y);
            payload->affine.sy = payload->scale_y.value;
        }
        BuildBgAffineParametersSignedCountView(&payload->affine, &dst, 1);
        WriteBgAffineDisplayShadowByteBankView(&dst, 2);
        payload->timer++;
        break;
    }
    }
    return 0;
}
