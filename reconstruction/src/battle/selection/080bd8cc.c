#include "abi/battle/nearby_unit_selection.h"

u8 AdvanceNearbyUnitSelection(struct NearbySelection *) asm("CoreFrontier_000BD8CC");
u8 AdvanceNearbyUnitSelection(struct NearbySelection *state)
{
    s32 attempts;
    u8 match;
    s8 x, y;
    switch (state->selector) {
    case 0: {
        u32 entry_index;
        register u32 entry_count asm("r1");
        attempts = 0;
        entry_index = state->index;
        entry_count = state->count;
        /* Entry compares the independently loaded index r0 and count r1.
           Keep the initialized count snapshot distinct from the loop latch. */
        asm ("" : "+r" (entry_count) : "r" (entry_index));
        if (entry_index < entry_count) do {
            u8 *unit = state->candidates[state->index]->unit;
            s8 *unit_x = (s8 *)(unit + 246);
            s8 *unit_y = (s8 *)(unit + 247);
            match = CheckUnitNeighborhood(state->context, *unit_x, *unit_y, 2);
            if (match == 1) {
                state->selected = state->candidates[state->index];
                if (ReadScaledEquipmentValue(state->selected->unit) / 10u != 0) {
                    state->selector = match;
                    return 1;
                }
            }
            ++state->index;
            if (++attempts > 1)
                return 1;
        } while (state->index < state->count);
        state->selector = 5;
        break;
    }
    case 1:
        state->selected->flags |= 0x40;
        state->selector = 2;
        state->continuation[state->depth++] = 2;
        state->selector = 3;
        break;
    case 2:
        FindNearbyPosition(state->selected, &x, &y, 2);
        state->result_x = x;
        state->result_y = y;
        state->found = 1;
        state->selector = 5;
        break;
    case 3:
        state->saved_mode = state->selected->mode;
        state->selected->mode = 48;
        PrepareNodeObject(state->selected);
        StartNodeObject(state->selected);
        state->selector = 4;
        break;
    case 4:
        ApplySelectedNode(state->context, 1, state->selected);
        if (IsObjectReady(state->selected->object) != 0) {
            state->selected->mode = state->saved_mode;
            state->selected->flags &= 0xbf;
            state->selector = state->continuation[--state->depth];
        }
        break;
    case 5:
        if (state->candidates != 0) {
            ReleaseCandidateArray(state->candidates);
            state->candidates = 0;
        }
        return 0;
    }
    return 1;
}
