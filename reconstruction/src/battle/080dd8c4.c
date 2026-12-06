/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DD8C4.c
 * Original SHA-256: 8c92afe0cfd7b8b16c797e718ec5f2a5dcc5b4c8d771ae7eea2b888814371027
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080DD8C4: complete 60-byte caller, including the callback literal.
 * 70b58ab00e9d0f9e009068460271062444716a46042090716846c471029103aa9382d582
 * 049004483821331c28f73cf90ab070bc02bc08475dc50d08
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct ScriptedBattleEffectParameters {
    void *effect_owner;
    u8 kind;
    u8 unknown_05;
    u8 unknown_06;
    u8 unknown_07;
    void *effect_script;
} ScriptedBattleEffectParameters;

typedef struct ScriptedBattleEffectDescriptor {
    u16 state;
    u8 unknown_02[2];
    const ScriptedBattleEffectParameters *parameters;
    u8 unknown_08[12];
    u16 delay;
    u16 flags;
    u8 unknown_18[4];
} ScriptedBattleEffectDescriptor;

typedef u32 (*ScriptedBattleEffectCallback)(void *task, void *descriptor, void *payload);

u32 StepScriptedBattleEffectTask(void *task, void *descriptor, void *payload) __asm__("func_080DC55C");
void *CreateTaskInCurrentGroup(ScriptedBattleEffectCallback callback, u16 payload_size,
                  void *descriptor, void *parent) __asm__("func_08005B6C");

static inline void *StartScriptedBattleEffectTask(const ScriptedBattleEffectParameters *parameters,
                               u16 delay, u16 flags, void *parent)
{
    ScriptedBattleEffectDescriptor descriptor;

    descriptor.delay = delay;
    descriptor.flags = flags;
    descriptor.parameters = parameters;
    return CreateTaskInCurrentGroup(StepScriptedBattleEffectTask, 0x38, &descriptor, parent);
}

void *CreateScriptedBattleEffectTask(void *effect_owner, void *effect_script, u8 kind,
                    u16 delay, u16 flags, void *parent) __asm__("func_080DD8C4");
void *CreateScriptedBattleEffectTask(void *effect_owner, void *effect_script, u8 kind,
                    u16 delay, u16 flags, void *parent)
{
    ScriptedBattleEffectParameters parameters;

    parameters.effect_owner = effect_owner;
    parameters.kind = kind;
    parameters.unknown_05 = 6;
    parameters.unknown_06 = 4;
    parameters.unknown_07 = 6;
    parameters.effect_script = effect_script;
    return StartScriptedBattleEffectTask(&parameters, delay, flags, parent);
}
