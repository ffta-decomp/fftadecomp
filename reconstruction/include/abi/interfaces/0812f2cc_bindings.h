#ifndef EFFECT_STATUS_EXEMPTIONS_H
#define EFFECT_STATUS_EXEMPTIONS_H
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
extern u32 UnitHasSaveGatedStatusPair(void *unit);
extern u32 PassesActorTargetStatusPolicy(void *actor, void *target);
extern u32 ReadEffectCategory(u32 effect_id);



#endif
