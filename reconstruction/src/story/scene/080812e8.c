typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct AnimationState AnimationState;
typedef void (*AnimationCallback)(void *context, AnimationState *state);

struct AnimationState {
    AnimationCallback callback;
    u32 unknown04;
    u16 value;
    u8 unknown0A[6];
    u8 flags;
    u8 unknown11;
    u8 sampleIndex;
};

extern const s8 animationDeltas[];
extern const s8 animationSamples[];
extern u32 AnimationRemainder(u32 value, u32 modulus);
extern void DispatchAnimationCallback(void *context, AnimationState *state,
                                      AnimationCallback callback);

void AdvanceAnimationState(void *context, AnimationState *state, u32 advance)
    __asm__("CoreScene34_000812E8");
void AdvanceAnimationState(void *context, AnimationState *state, u32 advance)
{
    u8 flags;

    if (state->callback == 0)
        return;

    flags = state->flags;
    if (advance != 0 && (flags & 2) != 0) {
        u32 modulus;
        register u32 remainderIndex __asm__("r0");

        if ((flags & 128) == 0) {
            register const s8 *table __asm__("r2") = animationDeltas;
            register u32 address __asm__("r0");
            register u32 sample __asm__("r0");
            u8 index;

            __asm__("" : "+r"(table));
            index = (*(volatile u8 *)&state->sampleIndex)++;
            address = index;
            address += (u32)table;
            __asm__("" : "+r"(address));
            sample = *(const u8 *)address;
            __asm__("" : "+r"(sample));
            state->value = (s8)sample + state->value;
            remainderIndex = *(volatile u8 *)&state->sampleIndex;
            __asm__ volatile ("" : "+r"(remainderIndex));
            modulus = 48;
        } else {
            register const s8 *table __asm__("r2") = animationSamples;
            register u32 address __asm__("r0");
            register u32 sample __asm__("r0");
            u8 index;

            __asm__("" : "+r"(table));
            index = (*(volatile u8 *)&state->sampleIndex)++;
            address = index;
            address += (u32)table;
            __asm__("" : "+r"(address));
            sample = *(const u8 *)address;
            __asm__("" : "+r"(sample));
            state->value = (s8)sample;
            remainderIndex = *(volatile u8 *)&state->sampleIndex;
            __asm__ volatile ("" : "+r"(remainderIndex));
            modulus = 40;
        }
        state->sampleIndex = AnimationRemainder(remainderIndex, modulus);
    }
    {
        register u32 dispatch __asm__("r0") = 1;

        dispatch &= flags;
        __asm__("" : "+r"(dispatch));
        if (dispatch != 0)
            DispatchAnimationCallback(context, state, state->callback);
    }
}
