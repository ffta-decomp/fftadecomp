#include "abi/interfaces/080a1b58_bindings.h"

#define ADDRESS_0200F8A8 0x0200f8a8

void InitializeBattleDirectionChoice(void *node, direction_s32 x,
    direction_s32 height, direction_s32 y, direction_s32 direction)
{
    InitializeDirectionChoiceObject((volatile DirectionChoiceObject *)ADDRESS_0200F8A8,
        node, (direction_s16)x, (direction_s16)height, (direction_s16)y,
        (direction_s8)direction);
}
