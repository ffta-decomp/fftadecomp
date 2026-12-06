#ifndef EFFECT195_ACTION_FEASIBILITY_H
#define EFFECT195_ACTION_FEASIBILITY_H
#include "ffta/unsigned_types.h"
typedef signed int s32;
struct ActionSimulation {
    void *actor;
    void *target;
    void *current_target;
    u8 unknown_0c[26];
    u16 flags;
};
typedef char SimulationFlagsOffset[((u32)&((struct ActionSimulation *)0)->flags == 38) ? 1 : -1];
extern struct ActionSimulation ActionSimulation __asm__("ActionSimulation");
extern void CollectActionEquipment(void *, u16 *) __asm__("Import_081306E0_Call_0812F0D8");
extern void InitializeActionSimulation(u32, u32, u32) __asm__("Import_081306E0_Call_0812F2A4");
extern void SelectActionSlot(u32) __asm__("Import_081306E0_Call_0812F328");
extern void SetActionTarget(void *) __asm__("Import_081306E0_Call_0812F34C");
extern u32 TestActionSlot(void) __asm__("Import_081306E0_Call_08130FBC");
extern void MarkActionSlot(u32) __asm__("Import_081306E0_Call_0812F39C");
extern u32 ReadActionKind(void) __asm__("Import_081306E0_Call_0812F358");
extern s32 EvaluateActionValue(void) __asm__("Import_081306E0_Call_08131B20");
u32 TestActionSimulationFeasible(void *, void *, u32) __asm__("CoreFrontier_001306E0");
#endif
