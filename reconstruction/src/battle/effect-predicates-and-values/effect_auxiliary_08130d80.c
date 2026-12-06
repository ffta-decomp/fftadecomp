typedef unsigned char u8;
typedef struct {
    unsigned int field0;
    u8 *target;
} EffectContext;

extern int UnitField19IsZero(const void *target) asm("RetailCall_080c8280");
int TestEffectTargetNotTypeNine(EffectContext *context) asm("EffectAuxiliary_00130D80");
int TestEffectTargetNotTypeNine(EffectContext *context)
{
    int result;
    if ((u8)UnitField19IsZero(context->target) == 0)
        result = context->target[6] != 9;
    else
        result = 0;
    return result;
}
