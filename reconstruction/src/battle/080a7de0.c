/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed char s8;
struct OwnerRecord { void *unit; u8 prefix[27]; s8 value; };
struct Controller { struct OwnerRecord *owner; void *command; u16 state; u16 depth; u16 stack[0]; };
extern void BeginController(void);
extern u8 ControllerReady(void);
extern u32 PollControllerFirst(void);
extern void BeginControllerFinal(void);
extern u32 PollControllerFinal(void);
extern void *CreateControllerCommand(u32 id, u32 zero, u32 argument);
extern u8 CommandReady(void *command);
extern void ReleaseCommand(void *command);
extern void SetUnitState(void *unit, u8 value);
extern void ApplyOwnerState(struct OwnerRecord *owner, u32 mode, int value, u32 zero);


u32 AdvanceUnitOwnerCommandController(struct Controller *controller)
{
    u32 ready;
    switch (controller->state) {
    case 0:
        BeginController();
        controller->state = 1;
        break;
    case 1:
        if (!ControllerReady()) break;
        ready = PollControllerFirst();
        goto test_completion;
    case 4:
        controller->command = CreateControllerCommand(360, 0, (u32)controller->owner);
        goto command_created;
    case 2:
        controller->command = CreateControllerCommand(342, 0, 1);
        goto command_created;
    case 3:
        controller->command = CreateControllerCommand(343, 0, 1);
    command_created:
        controller->state = 7;
        break;
    case 7:
        if (!CommandReady(controller->command)) break;
        ReleaseCommand(controller->command);
        controller->command = 0;
        goto pop_state;
    case 5:
        BeginControllerFinal();
        controller->state = 6;
        break;
    case 6:
        ready = PollControllerFinal();
    test_completion:
        if (!(u8)ready) break;
    pop_state:
        controller->state = controller->stack[--controller->depth];
        break;
    case 8:
        SetUnitState(controller->owner->unit, 0);
        ApplyOwnerState(controller->owner, 10, controller->owner->value, 0);
        return 0;
    }
    return 1;
}
