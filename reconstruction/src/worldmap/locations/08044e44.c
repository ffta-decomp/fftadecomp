/* Adapted from retained worker2 same-task C; historical three starts retained.
 * worker4 T4 tests actual runtime mode bitfield storage only. */
#include "abi/project/headers-ad9be16f66af5fb5-raw/ffta.h"

/* Preserve policy-specific continuations and the captured runtime record.
 * Helper-visible bytes are reloaded only at their original use sites. */
void CoreRegion_00044E44(u8 slot)
{
    u8 neighbors[4];
    u8 filtered[4];
    TrackedLocation *state;
    PersistentLocation *persistent;
    PolicyWord initial_flags;
    register u16 mode_source asm("r1");
    u32 mode;
    register u8 chosen asm("r0");
    u8 count;

    state = (TrackedLocation *)(gLocationContext + 0x7b8 + 52 * slot);
    if (gSaveData[0x2fbb] & 1)
        goto none;
    persistent = (PersistentLocation *)(gSaveData + 0x2e2e + 6 * slot);
    mode_source = state->flags.raw;
    mode = ((u32)mode_source << 22) >> 28;
    /* Actual R1 word feeds extraction before being captured as the R3
     * policy snapshot. Both values have real later consumers. */
    asm("" : "+r"(mode_source));
    initial_flags.raw = mode_source;
    switch (mode) {
    case 3: {
        u8 random_index;
        count = EnumerateLocationNeighbors(state->current_location, neighbors);
        if (count == 0)
            goto none;
        random_index = UnsignedRemainder((u8)NextRandom15(), count);
        chosen = neighbors[random_index];
        /* Retain the actual selected byte at this predecessor's definition;
         * it feeds the real shared next_location store. No emitted code. */
        asm("" : "+r"(chosen));
        goto selected;
    }
    case 1:
        state->route_count = FindLocationRoute(state->current_location,
                                 gLocationContext[0x7bc], state->route_bytes);
        if (state->route_count == 0)
            goto none;
        state->next_location = state->route_bytes[1];
        state->position_state = 0;
        break;
    case 2:
        if (state->current_location != state->target_location) {
            state->next_location = state->route_bytes[state->route_index + 1];
            state->position_state = 0;
            if ((u8)AreLocationsAdjacent(state->current_location, state->next_location) == 0) {
                state->flags.bits.mode = 0;
                persistent->first.bits.mode = 0;
                persistent->second.bits.mode = 0;
                state->position_state = 255;
            }
        } else {
            initial_flags.bits.mode = 0;
            state->flags.raw = initial_flags.raw;
            persistent->first.bits.mode = 0;
            persistent->second.bits.mode = 0;
            state->position_state = 255;
        }
        break;
    case 4:
        if (state->current_location != state->target_location) {
            state->next_location = state->route_bytes[state->route_index + 1];
            state->position_state = 0;
            if ((u8)AreLocationsAdjacent(state->current_location, state->next_location) == 0) {
                state->flags.bits.mode = 0;
                persistent->first.bits.mode = 0;
                persistent->second.bits.mode = 0;
                state->position_state = 255;
            }
        } else {
            u8 random_index;
            initial_flags.bits.mode = 3;
            state->flags.raw = initial_flags.raw;
            persistent->first.bits.mode = 3;
            persistent->second.bits.mode = 0;
            count = EnumerateLocationNeighbors(state->current_location, neighbors);
            if (count == 0)
                goto none;
            random_index = UnsignedRemainder((u8)NextRandom15(), count);
            chosen = neighbors[random_index];
            goto selected;
        }
        break;
    case 5: {
        u8 associated;
        u8 filtered_count;
        u8 index;
        u8 random_index;
        u32 random_value;
        register u8 *filtered_cursor asm("r4");
        count = EnumerateLocationNeighbors(state->current_location, neighbors);
        if (count == 0)
            goto none;
        associated = ResolveAssociatedLocation(persistent->association.bits.index);
        if (associated == state->current_location) {
            u8 direct_index;
            register u32 selected_neighbor asm("r0");
            direct_index = UnsignedRemainder((u8)NextRandom15(), count);
            /* The LDRB defines a full word; STRB later consumes its low byte.
             * Keep this real source value at its predecessor boundary. */
            selected_neighbor = neighbors[direct_index];
            asm("" : "+r"(selected_neighbor));
            chosen = selected_neighbor;
            goto selected;
        }
        index = 0;
        filtered_count = index;
        for (; index < count; index++) {
            u8 *neighbor_pointer;
            u8 neighbor;
            u8 loop_associated;
            neighbor_pointer = &neighbors[index];
            neighbor = *neighbor_pointer;
            loop_associated = ResolveAssociatedLocation(persistent->association.bits.index);
            if ((u8)AreLocationsAdjacent(neighbor, loop_associated)) {
                filtered[filtered_count] = *neighbor_pointer;
                filtered_count++;
            }
        }
        if (filtered_count != 0)
            goto choose_filtered;
none:
        state->position_state = 255;
        goto done;
choose_filtered:
        random_value = NextRandom15();
        filtered_cursor = filtered;
        /* Actual cursor definition follows random generation and precedes
         * remainder; it survives that call, then advances to the chosen byte. */
        asm("" : "+r"(filtered_cursor));
        random_index = UnsignedRemainder((u8)random_value, filtered_count);
        filtered_cursor += random_index;
        chosen = *filtered_cursor;
        goto selected;
    }
    case 0:
        goto none;
    }
done:
    return;
selected:
    state->next_location = chosen;
    state->position_state = 0;
}
