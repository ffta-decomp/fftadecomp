/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08115B6C.c
 * Original SHA-256: b34a7182588013f6c6e4d7c872104f3c6dca1d0299893a0f3ebf71c87a321290
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct ActorPaletteEffectDescriptor {
    u16 phase;
    u16 unknown_02;
    void *actor;
    u8 *object_ready;
} ActorPaletteEffectDescriptor;
typedef struct ActorPaletteEffectPayload {
    s16 x, y;
    u8 unknown_04[2];
    u8 palette;
    u8 unknown_07;
    u8 *object_ready;
    u8 *object;
    void *actor;
    void *palette_transition;
    void *resource;
    void *input_actor_record;
} ActorPaletteEffectPayload;
typedef struct { u16 colors[16]; } ActorPaletteBank;

extern const u8 ActorPaletteEffectResource[] __asm__("data_0894AC90");
extern const ActorPaletteBank ActorPaletteBanks[] __asm__("data_03003A60");
extern void *GetActorTargetRecord(void *, u8) __asm__("func_080DD4A4");
extern void *ProjectActorWithDefaultTransition(void *, s16 *, s16 *, s16 *) __asm__("func_080DD748");
extern u8 ExchangeActorPaletteSlot(void *, u32) __asm__("func_080DBC18");
extern void ReleaseDefinitionObject(void *) __asm__("func_08011428");
/* The caller supplies an actor word; the retained callee ignores that word. */
extern int ReadEffectStartGate(void *) __asm__("func_080DE488");
extern u8 ExchangeActorPaletteSlotAndCopyBank(void *, u32) __asm__("func_080DBC58");
extern void *BeginPaletteReferenceTransition(u16, u16, u16, u16, u8, u8) __asm__("func_08147D94");
extern void *CreatePaletteEffectResourceTask(const void *, void *) __asm__("func_080D4704");
extern void *ReleaseCompletedPaletteTransition(void *) __asm__("func_081484CC");
extern u32 ReadActorResourceAndOptionBytes(void *, u8 *, u8 *) __asm__("func_080DBD30");
extern u16 ReadActorHandleValue(void *) __asm__("func_080DBD48");
extern u32 CreateDefinitionObject(u32, u32, u16, u8, s16, s16, s16, s16, s16, u16) __asm__("func_08011348");
extern void SetDefinitionOptionByte(u8 *, u8) __asm__("func_08011118");
extern void SetDefinitionSecondaryOptionByte(u8 *, u8) __asm__("func_08011120");
extern void SetDefinitionOption2AByte(u8 *, u8) __asm__("func_08011138");
extern void *BeginSavedPaletteTransition(u16, u16, u16, const u16 *) __asm__("func_08147D2C");
extern void *ReleaseCompletedPaletteResourceTask(void *) __asm__("func_080D4774");

/* The byte signals object creation, before the final palette/resource release.
 * Helper signatures retain the original caller views, including narrowed
 * palette arguments and the unused word supplied to the global start gate. */
u32 RunActorPaletteObjectEffectTask(void *task, ActorPaletteEffectDescriptor *descriptor,
    ActorPaletteEffectPayload *payload) __asm__("func_08115B6C");
u32 RunActorPaletteObjectEffectTask(void *task, ActorPaletteEffectDescriptor *descriptor, ActorPaletteEffectPayload *payload)
{
    u8 primary_option, secondary_option;
    u32 resource;
    u16 handle_value;

    switch (descriptor->phase) {
    case 0:
        payload->input_actor_record = descriptor->actor;
        payload->object_ready = descriptor->object_ready;
        *payload->object_ready = 0;
        payload->actor = ProjectActorWithDefaultTransition(GetActorTargetRecord(payload->input_actor_record, 0),
                                     &payload->x, &payload->y, 0);
        break;
    case 1:
        if (payload->actor)
            ExchangeActorPaletteSlot(payload->actor, payload->palette);
        if (payload->object) {
            ReleaseDefinitionObject(payload->object);
            payload->object = 0;
        }
        break;
    case 0x100:
        if ((u8)ReadEffectStartGate(payload->actor)) {
            payload->palette = ExchangeActorPaletteSlotAndCopyBank(payload->actor, 7);
            payload->palette_transition = BeginPaletteReferenceTransition(0x170, 16, 12, 0x7FFF, 16, 16);
            payload->resource = CreatePaletteEffectResourceTask(ActorPaletteEffectResource, task);
            descriptor->phase++;
        }
        break;
    case 0x101:
        payload->palette_transition = ReleaseCompletedPaletteTransition(payload->palette_transition);
        if (!payload->palette_transition) {
            resource = ReadActorResourceAndOptionBytes(payload->actor, &primary_option, &secondary_option);
            handle_value = ReadActorHandleValue(payload->actor);
            payload->object = (u8 *)CreateDefinitionObject(resource, 0, 0, 0,
                payload->x, (s16)(payload->y + 8), 0, (s16)handle_value, 7, 6);
            SetDefinitionOptionByte(payload->object, primary_option);
            SetDefinitionSecondaryOptionByte(payload->object, secondary_option);
            SetDefinitionOption2AByte(payload->object, 1);
            payload->palette_transition = BeginSavedPaletteTransition(0x170, 16, 20,
                ActorPaletteBanks[payload->palette].colors);
            *payload->object_ready = 1;
            descriptor->phase++;
        }
        break;
    case 0x102:
        payload->palette_transition = ReleaseCompletedPaletteTransition(payload->palette_transition);
        if (!payload->palette_transition) {
            payload->resource = ReleaseCompletedPaletteResourceTask(payload->resource);
            if (!payload->resource)
                descriptor->phase++;
        }
        break;
    case 0x103:
        break;
    }
    return 0;
}
