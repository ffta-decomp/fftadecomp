typedef unsigned char u8;
typedef unsigned int u32;

extern u32 EffectApplicationCall_08131BB8(const void *unit);


u32 BattleDependency_00133BC4(const void *unit)
{
    return (u8)EffectApplicationCall_08131BB8(unit);
}
