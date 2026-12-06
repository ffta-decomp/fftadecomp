typedef unsigned int u32;
extern u32 QueryPairRate(void *actor, void *target, u32 mode, u32 option);


u32 ReadEffectPairQueryD388(void *actor, void *target)
{
    return QueryPairRate(actor, target, 2, 0);
}
