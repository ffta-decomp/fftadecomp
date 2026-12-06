#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0800DCC4.c; original SHA256 34f9b481d01c8d401e420c08426496b96eeb57256b7e4acafd423fc265d10e42; original notices retained; no additional license grant. */

struct BgAffineSrc {
    s32 texX;
    s32 texY;
    s16 scrX;
    s16 scrY;
    s16 sx;
    s16 sy;
    u16 alpha;
};

typedef struct {
    u8 unknown_00[0x0C];
    struct BgAffineSrc src;
} AffineWaveState;

extern AffineWaveState *func_0800C614(void *object);

void func_0800DCC4(void *object, const struct BgAffineSrc *src)
{
    AffineWaveState *state = func_0800C614(object);

    state->src.texX = src->texX;
    state->src.texY = src->texY;
    state->src.scrX = src->scrX;
    state->src.scrY = src->scrY;
    state->src.sx = src->sx;
    state->src.sy = src->sy;
    state->src.alpha = src->alpha;
}
