#ifndef FFTA_EFFECT_SCRIPT_TASKS_H
#define FFTA_EFFECT_SCRIPT_TASKS_H
#include "ffta/types.h"
void *CreateEffectScriptOrCommand21Task(void *owner, const void *script, u8 kind,
    u16 script_delay, u16 options, void *parent, s16 fallback_wait)
    __asm__("func_080DCFE4");
#endif
