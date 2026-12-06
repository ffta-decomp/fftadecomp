typedef unsigned int u32;
typedef int s32;
typedef signed short s16;
struct EffectRuleContext;
s32 CalculateEffectBase(struct EffectRuleContext *) __asm__("RetailCall_0813189c");
u32 NextEffectRandom(void) __asm__("RetailCall_08002804");
s32 DivideEffectSigned(s32 dividend, s32 divisor) __asm__("RetailCall_081426b8");
s32 RemainderEffectSigned(s32 dividend, s32 divisor) __asm__("RetailCall_08142950");
