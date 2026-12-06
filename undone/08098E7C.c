#include "interfaces.h"

u32 FindUnoccupiedDisplacementPoint(struct BattleContext *context,
    struct BattleUnit *source, struct BattleUnit *target,
    struct BattleUnit *optional, u8 *output_x, u8 *output_y)
{
    u8 delta[2];
    struct NodeSearch search;
    struct BattleNode *nodes[13];
    u8 *target_x = &target->x;
    u8 *target_y;
    u8 *delta_y;
    u8 y_difference;
    s8 direction;
    u8 x_step;
    u32 proposed_x, proposed_y;
    struct BattleNode *target_node;
    delta[0] = *target_x - source->x;
    target_y = &target->y;
    y_difference = (u8)(*target_y - source->y);
    delta_y = delta + 1;
    *delta_y = y_difference;
    direction = FindDisplacementDirection((s8)delta[0], (s8)y_difference);
    WriteDirectionStep(direction, delta, delta_y);
    x_step = delta[0];
    proposed_x = (u8)(x_step + *target_x);
    proposed_y = (u8)(*delta_y + *target_y);
    if ((u8)UnitStateEAHasBit3(target))
        return 0;
    search.unit = target;
    search.found = 0;
    VisitLinkedNodes(context->nodes, MatchNodeUnit, &search);
    target_node = search.found;
    if (target_node != 0) {
        s32 count = CollectContextNodes(context, nodes);
        struct BattleNode *lowest = 0;
        s32 minimum = 1024;
        s32 index = 0;
        for (; index < count; ++index) {
            struct BattleNode **slot = &nodes[index];
            if ((*slot)->priority < minimum && (u8)UnitStateEAHasBit3((*slot)->unit)) {
                u8 *association = &target_node->unit->order_association;
                u8 counter = ReadUnitCounterE6((*slot)->unit);
                if (*association == counter && (u8)CanBattleUnitTakeTurn((*slot)->unit)) {
                    struct BattleNode *selected = *slot;
                    minimum = selected->priority;
                    lowest = selected;
                }
            }
        }
        if (lowest != 0)
            return 0;
    }
    {
        s32 x = (s8)proposed_x;
        s32 y;
        s32 destination_height;
        if (x < 0)
            return 0;
        y = (s8)proposed_y;
        if (y < 0 || x > 15 || y > 15)
            return 0;
        if ((u16)(ReadEquipmentScaled(target) / 10) == 0)
            return 0;
        search.found = 0;
        search.x = x;
        search.y = y;
        VisitLinkedNodes(context->nodes, MatchNodeCoordinates, &search);
        if (search.found != 0 || !(u8)CanUnitOccupyPoint(target, x, y))
            return 0;
        destination_height = ReadUnitPointHeight(target, x, y);
        if (destination_height > ReadUnitPointHeight(target, (s8)target->x, (s8)target->y))
            return 0;
        if (optional != 0) {
            if (!(u8)CanUnitOccupyPoint(optional, x, y))
                return 0;
            if ((u16)(ReadEquipmentScaled(optional) / 10) == 0)
                return 0;
        }
    }
    *output_x = proposed_x;
    *output_y = proposed_y;
    return 1;
}
