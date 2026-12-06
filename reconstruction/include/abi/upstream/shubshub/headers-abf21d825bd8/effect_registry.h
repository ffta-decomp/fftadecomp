#ifndef GUARD_EFFECT_REGISTRY_H /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; include/effect_registry.h; SHA256 85c72193624bf05b27824f11c6402a1f54b23bc3c61f849e28717a4d16372da9; original notices retained. */
#define GUARD_EFFECT_REGISTRY_H

#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h"

typedef u32 (*EffectRegistryCallback)(void *task, void *request, void *payload);

typedef struct EffectRegistryEntry {
    EffectRegistryCallback callback;
    u16 size;
    u16 metadata;
} EffectRegistryEntry;

extern const EffectRegistryEntry data_083947D8[341];
extern const EffectRegistryEntry data_08395280[20];
void *func_080D3508(u16 id, void *object, u32 argument);

#endif
