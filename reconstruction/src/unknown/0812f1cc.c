typedef unsigned int u32;
typedef unsigned char u8;
extern u32 QueryTargetProperty(void *target);

u32 EffectDirect_0012F1CC(void *target)
{
    return (u8)QueryTargetProperty(target);
}
