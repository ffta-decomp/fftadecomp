#ifndef FFTA_GROUP_EFFECT_SEQUENCE_H
#define FFTA_GROUP_EFFECT_SEQUENCE_H
#include "ffta/types.h"
struct EffectCommandObjectView;
void *StartGroupCommandEffectSequence(void *group, struct EffectCommandObjectView **out,
    u16 command, u8 count, u8 *finished, const void *entries,
    u16 flags, u16 delay, void *parent) __asm__("func_080DDF68");
#endif
