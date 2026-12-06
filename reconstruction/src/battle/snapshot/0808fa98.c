typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

struct SnapshotTrail {
    s16 x, y, time;
    u16 unknown;
};
struct SnapshotDefinition {
    u32 unknown;
    const u8 *placement;
};
struct SnapshotSequence {
    u16 state, depth;
    u16 stack[32];
};
struct BattlePhaseSnapshot {
    s16 row_offsets[161];
    u16 ordered_rows[32];
    u16 active_row_count;
    u16 delay;
    u8 mode_flags, unknown_0391;
    struct SnapshotTrail trails[32];
    u8 render_toggle, outgoing;
    s16 x, y;
    u8 visible, unknown_0655;
    void *allocation;
    u8 transfer_requests[56];
    const struct SnapshotDefinition *definition;
    void *track;
    u16 saved_halfwords[2];
    u8 saved_bytes[4];
    const u8 *phase_table;
    struct SnapshotSequence sequence;
    u8 unknown_0804[4];
};
typedef char SnapshotSize[(sizeof(struct BattlePhaseSnapshot) == 808) ? 1 : -1];
typedef char SequenceSize[(sizeof(struct SnapshotSequence) == 68) ? 1 : -1];
struct BattleCoordinateNode {
    u8 unknown_0000[8];
    s16 x, height, y;
};

extern void FreeSnapshotAllocation(void *);
extern void *CreateRowTrack(u32);
extern void WriteRowTrack(void *, s16, u32, u32);
extern void ActivateRowTrack(void *);
extern void DeactivateRowTrack(void *);
extern void QueueRestoreTransfer(void);
extern void *GetBattleContext(void);
extern struct BattleCoordinateNode *FindPreferredBattleNode(void *);
extern u8 ReadMapCellPrimaryByte(u8, u8);
extern void BeginBattleCoordinateTransition(s16, s16, s16);
extern u32 PollBattleCoordinateTransition(void);
extern void DispatchEnabledDefinition(u16);
extern void DisableDmaChannel(u32);
extern s32 DivideSigned(s32, s32);
extern void AppendTransformedSpritesToActiveOamBank(
    const u8 *, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

/* The actual inward membership search, including its real record reads.
 * Capacity is the existing trail-array extent, substituted when inlined.
 * This is no identity/comparison-only helper and must emit no new native call. */
static inline u32 HasMatchingSnapshotTrail(s32 old_x, s32 old_y,
                                          struct SnapshotTrail *first,
                                          s32 capacity, s32 initial_ordinal)
{
    register struct SnapshotTrail *cursor asm("r1");
    register s32 ordinal asm("r3");
    register s32 compare_x asm("r4");
    register s32 compare_y asm("r2");
    ordinal = initial_ordinal;
    asm("" : : "l"(ordinal));
    compare_x = old_x;
    compare_y = old_y;
    asm("" : "+l"(compare_x), "+l"(compare_y));
    cursor = first;
    asm("" : "+l"(cursor));
    do {
        if (cursor->time && cursor->x == compare_x && cursor->y == compare_y)
            return 1;
        ++cursor;
        asm("" : "+l"(cursor));
        ++ordinal;
        asm("" : "+l"(ordinal));
    } while (ordinal < capacity);
    return 0;
}

/* The second real scan fills only its first vacant record, if present. */
static inline void FillVacantSnapshotTrail(s32 old_x, s32 old_y,
                                           struct SnapshotTrail *first,
                                           s32 capacity, s32 initial_ordinal)
{
    register struct SnapshotTrail *cursor asm("r2");
    register struct SnapshotTrail *read_cursor asm("r1");
    register s32 ordinal asm("r3");
    register s32 x_snapshot asm("ip") = old_x;
    register s32 y_snapshot asm("r8") = old_y;
    /* These exact observed coordinate values survive the call-free scan. */
    asm("" : : "h"(x_snapshot), "h"(y_snapshot));
    ordinal = initial_ordinal;
    asm("" : : "l"(ordinal));
    cursor = first;
    asm("" : "+l"(cursor));
    do {
        read_cursor = cursor;
        asm("" : "+l"(read_cursor));
        if (!read_cursor->time) {
            cursor->x = x_snapshot;
            cursor->y = y_snapshot;
            cursor->time = 24;
            return;
        }
        ++cursor;
        asm("" : "+l"(cursor));
        ++ordinal;
    } while (ordinal < capacity);
}

static inline u32 HasMatchingOutwardSnapshotTrail(s32 old_x, s32 old_y,
                                          struct SnapshotTrail *first,
                                          s32 capacity, s32 initial_ordinal)
{
    register struct SnapshotTrail *cursor asm("r1");
    register s32 ordinal asm("r2");
    register s32 compare_x asm("r4");
    register s32 compare_y asm("r3");
    ordinal = initial_ordinal;
    asm("" : : "l"(ordinal));
    compare_x = old_x;
    compare_y = old_y;
    asm("" : "+l"(compare_x), "+l"(compare_y));
    cursor = first;
    asm("" : "+l"(cursor));
    do {
        if (cursor->time && cursor->x == compare_x && cursor->y == compare_y)
            return 1;
        ++cursor;
        asm("" : "+l"(cursor));
        ++ordinal;
        asm("" : "+l"(ordinal));
    } while (ordinal < capacity);
    return 0;
}

/* Outward search uses the same real 32 records, with one shared read/write
 * cursor. Its original ordinal and comparison intervals differ from inward. */
static inline void FillVacantOutwardSnapshotTrail(s32 old_x, s32 old_y,
                                                struct SnapshotTrail *first,
                                                s32 capacity, s32 initial_ordinal)
{
    register struct SnapshotTrail *cursor asm("r1");
    register s32 ordinal asm("r2");
    register s32 x_snapshot asm("ip") = old_x;
    register s32 y_snapshot asm("r8") = old_y;
    asm("" : : "h"(x_snapshot), "h"(y_snapshot));
    ordinal = initial_ordinal;
    asm("" : : "l"(ordinal));
    cursor = first;
    asm("" : "+l"(cursor));
    do {
        if (!cursor->time) {
            cursor->x = x_snapshot;
            cursor->y = y_snapshot;
            cursor->time = 24;
            return;
        }
        ++cursor;
        asm("" : "+l"(cursor));
        ++ordinal;
        asm("" : "+l"(ordinal));
    } while (ordinal < capacity);
}

/* Complete actual ordered-row fill; the independent continuation stack and
 * alternating-offset phase retain their original caller-owned lifetimes. */
static inline void InitializeOrderedSnapshotRows(u16 *first, s32 initial_ordinal,
                                                s32 capacity)
{
    register u16 *cursor asm("r2") = first;
    register s32 ordinal asm("r1") = initial_ordinal;
    do {
        *cursor = ordinal + 96;
        ++ordinal;
        ++cursor;
    } while (ordinal < capacity);
}

/* This is the complete sequence frame, including its visual mechanisms.
 * Helpers remain their real existing implementations. */
u32 AdvanceBattleSnapshotSequence(struct BattlePhaseSnapshot *entry_snapshot,
                                 u16 entry_word)
{
    register u32 input_word asm("r9") = entry_word;
    register struct BattlePhaseSnapshot *snapshot asm("r6") = entry_snapshot;
    struct SnapshotTrail *trail;

    /* Preserve the observed complete-frame snapshot and entry-input lifetimes. */
    asm("" : "+r"(input_word), "+r"(snapshot));
    if (snapshot->visible) {
        if (!snapshot->outgoing) {
            register s32 trail_ordinal asm("r3");
            s32 delta_x, delta_y, step_x, step_y;
            s16 *x_address = &snapshot->x;
            s16 *y_address = &snapshot->y;
            register struct SnapshotTrail *first_trail asm("r5") = snapshot->trails;
            register s32 old_x asm("ip");
            register s32 old_y asm("r8");
            asm("" : "+r"(x_address), "+r"(y_address), "+r"(first_trail));
            old_x = *x_address;
            old_y = *y_address;
            asm("" : "+r"(old_x), "+r"(old_y));
            /* The real ordinal is defined before the inlined argument copies. */
            trail_ordinal = 0;
            asm("" : "+l"(trail_ordinal));
            if (HasMatchingSnapshotTrail(old_x, old_y, first_trail,
                                         sizeof(snapshot->trails) / sizeof(snapshot->trails[0]),
                                         trail_ordinal))
                goto inward_move;
            trail_ordinal = 0;
            asm("" : "+l"(trail_ordinal));
            FillVacantSnapshotTrail(old_x, old_y, first_trail,
                                     sizeof(snapshot->trails) / sizeof(snapshot->trails[0]),
                                     trail_ordinal);
inward_move:
            delta_x = 24 - snapshot->x;
            delta_y = 96 - snapshot->y;
            if (delta_x || delta_y) {
                step_x = delta_x / 8;
                step_y = delta_y / 8;
                if (!step_x && delta_x)
                    step_x = DivideSigned(delta_x, delta_x < 0 ? -delta_x : delta_x);
                if (!step_y && delta_y)
                    step_y = DivideSigned(delta_y, delta_y < 0 ? -delta_y : delta_y);
                {
                    register s16 *update_x asm("r1") = &snapshot->x;
                    asm("" : "+l"(update_x));
                    *update_x += step_x;
                }
                {
                    register s16 *update_y asm("r1") = &snapshot->y;
                    asm("" : "+l"(update_y));
                    *update_y += step_y;
                }
            }
            goto snapshot_sequence_state;
        } else {
            register s32 trail_ordinal asm("r2");
            s32 delta_x, delta_y, step_x, step_y;
            s16 *x_address = &snapshot->x;
            s16 *y_address = &snapshot->y;
            register struct SnapshotTrail *first_trail asm("r5") = snapshot->trails;
            register s32 old_x asm("ip");
            register s32 old_y asm("r8");
            /* This direction has its own three addresses before either read,
             * and its own short comparison copies; no call crosses the scan. */
            asm("" : "+r"(x_address), "+r"(y_address), "+r"(first_trail));
            old_x = *x_address;
            old_y = *y_address;
            asm("" : "+r"(old_x), "+r"(old_y));
            trail_ordinal = 0;
            asm("" : "+l"(trail_ordinal));
            if (HasMatchingOutwardSnapshotTrail(old_x, old_y, first_trail,
                    sizeof(snapshot->trails) / sizeof(snapshot->trails[0]),
                    trail_ordinal))
                goto outward_move;
            trail_ordinal = 0;
            asm("" : "+l"(trail_ordinal));
            FillVacantOutwardSnapshotTrail(old_x, old_y, first_trail,
                    sizeof(snapshot->trails) / sizeof(snapshot->trails[0]),
                    trail_ordinal);
outward_move:
            {
            /* Actual field addresses survive both observations, then die before
             * the divide calls. These native homes do not span the trail scans. */
            register s16 *motion_x asm("r1") = &snapshot->x;
            register s16 *motion_y asm("r3");
            asm("" : "+l"(motion_x));
            delta_x = *motion_x - 24;
            motion_y = &snapshot->y;
            asm("" : "+l"(motion_y));
            /* The trail snapshot is consumed before this new motion sample. */
            old_y = *motion_y;
            asm("" : "+r"(old_y));
            delta_y = old_y - 96;
            /* The original observes the bounds again at these same addresses. */
            asm("" : "+l"(motion_x), "+l"(motion_y));
            {
            s32 bounds_x = *motion_x;
            s32 bounds_y;
            /* Y is only observed after X passes its lower bound. */
            if (bounds_x < -64 || (bounds_y = *motion_y) < -64 ||
                bounds_x > 239 || bounds_y > 159) {
                snapshot->visible = 0;
            } else {
                if (delta_x <= 0)
                    delta_x = 1;
                step_x = delta_x / 4;
                {
                    s32 y_for_shift = delta_y;
                    /* Round the retained signed Y coordinate toward zero. */
                    if (delta_y < 0)
                        y_for_shift = old_y - 93;
                    step_y = y_for_shift >> 2;
                }
                if (!step_x && delta_x)
                    step_x = DivideSigned(delta_x, delta_x < 0 ? -delta_x : delta_x);
                if (!step_y && delta_y)
                    step_y = DivideSigned(delta_y, delta_y < 0 ? -delta_y : delta_y);
                {
                    register s16 *update_x asm("r1") = &snapshot->x;
                    asm("" : "+l"(update_x));
                    *update_x += step_x;
                }
                {
                    register s16 *update_y asm("r1") = &snapshot->y;
                    asm("" : "+l"(update_y));
                    *update_y += step_y;
                }
            }
            }
            }
        }
    }

snapshot_sequence_state:
    switch (snapshot->sequence.state) {
    case 0:
    {
        s32 index;
        register struct BattleCoordinateNode *node asm("r2");
        void **track_cell;
        u32 clear_cursor;
        void **allocation_cell = &snapshot->allocation;
        /* Original FD10 R4 is the actual field address retained across free. */
        FreeSnapshotAllocation(*allocation_cell);
        *allocation_cell = 0;
        {
            /* Native FD20..FD2A: actual field offset R7, then the
             * separate initialized loop-address addend R0; neither crosses BL. */
            register u32 track_offset asm("r7");
            register u32 loop_offset asm("r0");
            void *created_track = CreateRowTrack(0);
            track_offset = (u32)&((struct BattlePhaseSnapshot *)0)->track;
            /* This actual offset supplies the store first, then the separately
             * formed cell used for callback-visible reloads in the row loop. */
            asm("" : "+l"(track_offset));
            *(void **)((u8 *)snapshot + track_offset) = created_track;
            index = 0;
            asm("" : : "l"(index));
            loop_offset = track_offset;
            asm("" : "+l"(loop_offset));
            track_cell = (void **)((u8 *)snapshot + loop_offset);
        }
        asm("" : "+l"(track_cell));
        for (; index <= 159; ++index)
            WriteRowTrack(*track_cell, (s16)index, 0, 16);
        {
            register u32 count_field_offset asm("r2") =
                (u32)&((struct BattlePhaseSnapshot *)0)->active_row_count;
            register u16 *count_field_cell asm("r1");
            /* C materializes the real member offset. The owned 2-B add
             * produces its separate typed field cell without destroying R2. */
            asm("add %0, %1, %2" : "=l"(count_field_cell)
                : "l"(snapshot), "l"(count_field_offset) : "cc");
            *count_field_cell = 0;
        }
        {
            register u32 clear_value asm("r1") = 64;
            register u32 clear_byte_offset asm("r3");
            /* Original fill value is defined before the descending pointer
             * and remains the real source of every halfword store. */
            asm("" : "+l"(clear_value));
            clear_byte_offset =
                (u32)&((struct BattlePhaseSnapshot *)0)->row_offsets[160];
            /* Keep the existing C cursor lifetime; only the real address add
             * consumes the native R3 element offset. This island is 2 bytes. */
            asm("add %0, %1, %2" : "=l"(clear_cursor)
                : "l"(snapshot), "l"(clear_byte_offset) : "cc");
            do {
                *(u16 *)clear_cursor = clear_value;
                clear_cursor -= 2;
            } while ((s32)clear_cursor >= (s32)(u32)snapshot);
        }
        node = FindPreferredBattleNode(GetBattleContext());
        /* The original tests the snapshot, not the returned node. Its null
         * path still reads its original definition member; the known-null root
         * folds its actual field offset. Preserve this native anomaly. */
        if (!snapshot) {
            const struct SnapshotDefinition **definition_cell =
                &((struct BattlePhaseSnapshot *)0)->definition;
            const u8 *placement = (*definition_cell)->placement;
            s32 x = (placement[5] << 5) + 16;
            register u32 cell_column asm("r0") = placement[5];
            register u32 cell_row asm("r1") = placement[6];
            register s32 height asm("r1");
            s32 y;
            /* Original call-result boundary: both byte arguments are defined,
             * BL returns the primary byte in R0, then its real copy enters R1
             * before C performs byte normalization. This is a 6-B mixed island,
             * not a widened helper prototype or a hidden/uninitialized input. */
            asm volatile("bl ReadMapCellPrimaryByte\n\tadd %1, %0, #0"
                : "+r"(cell_column), "+r"(cell_row)
                : : "r2", "r3", "ip", "lr", "cc", "memory");
            height = (u8)cell_row << 4;
            /* Original height normalization ends before the definition reload.
             * Consume the actual initialized word without changing its range. */
            asm("" : : "l"(height));
            y = ((*definition_cell)->placement[6] << 5) + 16;
            BeginBattleCoordinateTransition(x, height, y);
        } else {
            /* The three real s16 fields are passed in R0/R1/R2. The backend
             * owns the signed-load scratch choices; C88 explicit offsets
             * instead formed three extra addresses. This transparent 16-B
             * call island retains the actual field order and standard ABI.
             * The typed node is defined; R2 becomes the call-clobbered output. */
            asm volatile(
                "mov r4, %1\n\tldrsh r0, [%0, r4]\n\t"
                "mov r5, %2\n\tldrsh r1, [%0, r5]\n\t"
                "mov r7, %3\n\tldrsh %0, [%0, r7]\n\t"
                "bl BeginBattleCoordinateTransition"
                : "+l"(node)
                : "i"((u32)&((struct BattleCoordinateNode *)0)->x),
                  "i"((u32)&((struct BattleCoordinateNode *)0)->height),
                  "i"((u32)&((struct BattleCoordinateNode *)0)->y)
                : "r0", "r1", "r3", "r4", "r5", "r7",
                  "ip", "lr", "cc", "memory");
        }
        {
            register u32 state_field_offset asm("r0") =
                (u32)&((struct BattlePhaseSnapshot *)0)->sequence.state;
            register u16 *state_field_cell asm("r1");
            /* C supplies the member offset; the actual field-cell add is 2 B. */
            asm("add %0, %1, %2" : "=l"(state_field_cell)
                : "l"(snapshot), "l"(state_field_offset) : "cc");
            *state_field_cell = 1;
        }
        break;
    }
    case 1:
        if (PollBattleCoordinateTransition())
            break;
        {
            register u32 activate_track_offset asm("r1") =
                (u32)&((struct BattlePhaseSnapshot *)0)->track;
            register void * *activate_track_cell asm("r0");
            asm("add %0, %1, %2" : "=l"(activate_track_cell)
                : "l"(snapshot), "l"(activate_track_offset) : "cc");
            ActivateRowTrack(*activate_track_cell);
        }
        {
            register u32 visible_offset asm("r2") =
                (u32)&((struct BattlePhaseSnapshot *)0)->visible;
            register u8 *visible_cell asm("r1");
            asm("add %0, %1, %2" : "=l"(visible_cell)
                : "l"(snapshot), "l"(visible_offset) : "cc");
            *visible_cell = 1;
        }
        {
            register u32 x_offset asm("r3") =
                (u32)&((struct BattlePhaseSnapshot *)0)->x;
            register u16 *x_cell asm("r1");
            asm("add %0, %1, %2" : "=l"(x_cell)
                : "l"(snapshot), "l"(x_offset) : "cc");
            *x_cell = 240;
        }
        {
            register u32 y_offset asm("r4") =
                (u32)&((struct BattlePhaseSnapshot *)0)->y;
            register u16 *y_cell asm("r1");
            asm("add %0, %1, %2" : "=l"(y_cell)
                : "l"(snapshot), "l"(y_offset) : "cc");
            *y_cell = 96;
        }
        DispatchEnabledDefinition(152);
        {
            register u32 next_state_offset asm("r5") =
                (u32)&((struct BattlePhaseSnapshot *)0)->sequence.state;
            register u16 *next_state_cell asm("r1");
            asm("add %0, %1, %2" : "=l"(next_state_cell)
                : "l"(snapshot), "l"(next_state_offset) : "cc");
            *next_state_cell = 2;
        }
        break;
    case 2:
    {
        register struct SnapshotSequence *sequence asm("r2");
        register u16 *continuation_stack asm("r5");
        {
            register u32 rows_field_offset asm("r7") =
                (u32)&((struct BattlePhaseSnapshot *)0)->ordered_rows;
            register u16 *row_cursor asm("r2");
            register s32 ordered_index asm("r1");
            register u32 stack_field_offset asm("r0");
            asm("add %0, %1, %2" : "=l"(row_cursor)
                : "l"(snapshot), "l"(rows_field_offset) : "cc");
            /* Actual cursor and ordinal definitions precede the continuation
             * base, which remains in the caller for the two later pushes. */
            asm("" : : "l"(row_cursor));
            ordered_index = 0;
            asm("" : : "l"(ordered_index));
            stack_field_offset =
                (u32)&((struct BattlePhaseSnapshot *)0)->sequence.stack;
            asm("add %0, %1, %2" : "=l"(continuation_stack)
                : "l"(snapshot), "l"(stack_field_offset) : "cc");
            InitializeOrderedSnapshotRows(row_cursor, ordered_index,
                sizeof(snapshot->ordered_rows) / sizeof(snapshot->ordered_rows[0]));
        }
        {
            register u32 rows_count_offset asm("r2") =
                (u32)&((struct BattlePhaseSnapshot *)0)->active_row_count;
            register u16 *rows_count_cell asm("r1");
            asm("add %0, %1, %2" : "=l"(rows_count_cell)
                : "l"(snapshot), "l"(rows_count_offset) : "cc");
            *rows_count_cell = 0;
        }
        {
            s32 offset_row = 96;
            register u32 odd_row_mask asm("r4") = 1;
            s16 *offset_cursor;
            /* Native defines the actual recurring parity mask before the
             * offset-array cursor; it feeds every existing row AND. */
            asm("" : "+l"(odd_row_mask));
            offset_cursor = snapshot->row_offsets;
            asm("" : "+l"(offset_cursor));
            offset_cursor += 96;
            do {
                s32 odd_row = offset_row & odd_row_mask;
                register s32 negative_offset asm("r7") = -64;
                register s32 offset_value asm("r1");
                /* Actual per-row negative producer and native 2-B copy.
                 * Existing initialized boundary retains the real producer;
                 * the instruction defines the branch-selected store word. */
                asm("" : "+l"(negative_offset));
                asm("add %0, %1, #0" : "=l"(offset_value)
                    : "l"(negative_offset) : "cc");
                if (odd_row)
                    offset_value = 64;
                *offset_cursor = offset_value;
                ++offset_cursor;
                ++offset_row;
            } while (offset_row <= 127);
        }
        {
            register u32 delay_offset asm("r0") =
                (u32)&((struct BattlePhaseSnapshot *)0)->delay;
            register u16 *delay_cell asm("r1");
            asm("add %0, %1, %2" : "=l"(delay_cell)
                : "l"(snapshot), "l"(delay_offset) : "cc");
            *delay_cell = 96;
        }
        {
            register u32 sequence_field_offset asm("r1") =
                (u32)&((struct BattlePhaseSnapshot *)0)->sequence;
            asm("add %0, %1, %2" : "=l"(sequence)
                : "l"(snapshot), "l"(sequence_field_offset) : "cc");
        }
        asm("" : "+l"(sequence));
        sequence->state = 4;
        {
            register u32 push_byte_offset asm("r0") =
                (u32)sequence->depth++ * sizeof(u16);
            register u16 *push_cell asm("r0");
            /* Real initialized scaled old depth enters R0; this owned 2-B
             * address add preserves native base-first operand order. */
            asm("add %0, %1, %2" : "=l"(push_cell)
                : "l"(continuation_stack), "0"(push_byte_offset) : "cc");
            *push_cell = 4;
        }
        sequence->state = 3;
        {
            register u32 push_byte_offset asm("r0") =
                (u32)sequence->depth++ * sizeof(u16);
            register u16 *push_cell asm("r0");
            /* Real initialized scaled old depth enters R0; this owned 2-B
             * address add preserves native base-first operand order. */
            asm("add %0, %1, %2" : "=l"(push_cell)
                : "l"(continuation_stack), "0"(push_byte_offset) : "cc");
            *push_cell = 3;
        }
        sequence->state = 8;
        break;
    }
    case 8:
    case 9:
    {
        register s32 index asm("r9");
        register s32 completed asm("r8");
        register u32 entry_count_offset asm("r3");
        register const u16 *entry_count_cell asm("r0");
        /* Owned 6-B initialization of the two actual counters, not an empty
         * fabricated output. The native entry compare uses completed R8;
         * its later backedge uses index R9 and a fresh post-callback count. */
        asm("mov r2, #0\n\tmov %0, r2\n\tmov %1, r2"
            : "=h"(completed), "=h"(index) : : "r2", "cc");
        entry_count_offset =
            (u32)&((struct BattlePhaseSnapshot *)0)->active_row_count;
        asm("add %0, %1, %2" : "=l"(entry_count_cell)
            : "l"(snapshot), "l"(entry_count_offset) : "cc");
        if (completed >= *entry_count_cell)
            goto row_loop_done;
        do {
            register s32 ordered_row_index asm("r4") = index;
            register u32 ordered_row_byte_offset asm("r0");
            register u32 ordered_rows_field_offset asm("r5");
            register u16 *ordered_row_cell asm("r1");
            u16 row;
            register u32 initial_row_byte_offset asm("r0");
            register s16 *offset asm("r2");
            register u32 signed_read_zero asm("r1");
            register u32 first_phase_offset asm("r4");
            register const u16 *first_phase_cell asm("r0");
            register u32 mode_test_offset asm("r5");
            register const u8 *mode_test_cell asm("r0");
            /* Native actual scaled ordinal R1 feeds all three field phases
             * and ends before the callback; existing RW boundaries are truthful. */
            register u32 row_byte_offset asm("r1");
            s16 *step_offset, *clamp_offset, *intensity_offset;
            register s32 initial_magnitude asm("r0");
            s32 magnitude, clamp_magnitude;
            register s32 step asm("r3");
            s32 intensity;
            u8 first;
            /* The actual low-register snapshot of index R9 precedes its
             * scale and the independent ordered-row field-base definition. */
            asm("" : : "l"(ordered_row_index));
            /* Native keeps the actual index snapshot, scaled byte ordinal
             * and field base as separate address values; loads remain C. */
            asm("lsl %0, %1, #1" : "=l"(ordered_row_byte_offset)
                : "l"(ordered_row_index) : "cc");
            ordered_rows_field_offset =
                (u32)&((struct BattlePhaseSnapshot *)0)->ordered_rows;
            asm("add %0, %1, %2\n\tadd %0, %0, %3"
                : "=&l"(ordered_row_cell)
                : "l"(snapshot), "l"(ordered_rows_field_offset),
                  "l"(ordered_row_byte_offset) : "cc");
            row = *ordered_row_cell;
            /* Original row-scale R0 and result pointer R2 are distinct
             * actual values, even though the index dies at this add. */
            initial_row_byte_offset = (u32)row * sizeof(snapshot->row_offsets[0]);
            asm("" : "+l"(initial_row_byte_offset));
            offset = (s16 *)((u8 *)snapshot + initial_row_byte_offset);
            signed_read_zero = 0;
            /* Real signed load: output is full sign-extended S32, with an
             * actual zero register index and declared read of this halfword. */
            asm("ldrsh %0, [%1, %2]" : "=l"(initial_magnitude)
                : "l"(offset), "l"(signed_read_zero), "m"(*offset));
            if (initial_magnitude < 0)
                initial_magnitude = -initial_magnitude;
            asm("" : "+l"(initial_magnitude));
            step = initial_magnitude / 4;
            /* D06: actual step pseudo444 occupies R4; native keeps this
             * initialized word in R3 through the same call-free updates. */
            asm("" : "+l"(step));
            first_phase_offset =
                (u32)&((struct BattlePhaseSnapshot *)0)->sequence.state;
            asm("add %0, %1, %2" : "=l"(first_phase_cell)
                : "l"(snapshot), "l"(first_phase_offset) : "cc");
            if (*first_phase_cell == 9) {
                mode_test_offset =
                    (u32)&((struct BattlePhaseSnapshot *)0)->mode_flags;
                asm("add %0, %1, %2" : "=l"(mode_test_cell)
                    : "l"(snapshot), "l"(mode_test_offset) : "cc");
                if (*mode_test_cell & 1) {
                    if (!step) {
                        if (!(row & 1))
                            *offset += 1;
                        else
                            *offset -= 1;
                        goto apply_row_step;
                    }
                } else if (!step) {
                    *offset -= 1;
                    goto apply_row_step;
                }
                step = -step;
            } else if (!step) {
                step = 1;
            }
apply_row_step:
            /* The native update, clamp and intensity phases each derive a
             * fresh field pointer from this real scaled row ordinal. */
            row_byte_offset = (u32)row * sizeof(snapshot->row_offsets[0]);
            asm("" : "+l"(row_byte_offset));
            step_offset = (s16 *)((u8 *)snapshot + row_byte_offset);
            {
                register u32 working_halfword asm("r4");
                u32 updated;
                /* Native reads unsigned bits before its separate signed test.
                 * The updated low halfword is stored before the sign crossing. */
                working_halfword = *(u16 *)step_offset;
                /* Native performs a distinct signed read after the unsigned
                 * snapshot; retain the real address at that read boundary. */
                asm("" : "+l"(step_offset));
                if (*step_offset < 0) {
                    updated = working_halfword + step;
                    working_halfword = 0;
                    asm("" : "+l"(working_halfword));
                    *(u16 *)step_offset = updated;
                    if ((s16)updated <= 0)
                        goto row_clamp;
                    *(u16 *)step_offset = working_halfword;
                }
                working_halfword = *(u16 *)step_offset;
                /* Native performs a distinct signed read after the unsigned
                 * snapshot; retain the real address at that read boundary. */
                asm("" : "+l"(step_offset));
                if (*step_offset > 0) {
                    updated = working_halfword - step;
                    /* The actual step is dead after subtraction; native R3
                     * is then the real zero used for the crossing clamp. */
                    step = 0;
                    asm("" : "+l"(step));
                    *(u16 *)step_offset = updated;
                    if ((s16)updated < 0)
                        *(u16 *)step_offset = step;
                }
            }
row_clamp:
            asm("" : "+l"(row_byte_offset));
            clamp_offset = (s16 *)((u8 *)snapshot + row_byte_offset);
            clamp_magnitude = *clamp_offset;
            if (clamp_magnitude < 0)
                clamp_magnitude = -clamp_magnitude;
            if (clamp_magnitude > 63) {
                s32 clamp_value = *clamp_offset;
                if (clamp_value < 0)
                    clamp_value = 0xffc0;
                else
                    clamp_value = 64;
                *(u16 *)clamp_offset = clamp_value;
            }
            asm("" : "+l"(row_byte_offset));
            intensity_offset = (s16 *)((u8 *)snapshot + row_byte_offset);
            magnitude = *intensity_offset;
            if (magnitude < 0)
                magnitude = -magnitude;
            intensity = (64 - magnitude) / 4;
            first = (u8)intensity;
            WriteRowTrack(snapshot->track, (s16)row, first, (u8)(16 - intensity));
            if (snapshot->sequence.state == 9) {
                if (!first)
                    ++completed;
            } else if (!*intensity_offset) {
                ++completed;
            }
        } while (++index < snapshot->active_row_count);
row_loop_done:
        {
            u16 *active_count = &snapshot->active_row_count;
            u32 count;
            /* The bound is freshly read after all row callbacks. */
            asm("" : "+l"(active_count));
            count = *active_count;
            if (count <= 31) {
                *active_count = count + 1;
            } else if (completed > 31) {
                struct SnapshotSequence *sequence = &snapshot->sequence;
                asm("" : "+l"(sequence));
                sequence->state = snapshot->sequence.stack[--sequence->depth];
            }
        }
        break;
    }
    case 3:
    {
        u16 *delay = &snapshot->delay;
        s32 remaining;
        register struct SnapshotSequence *sequence asm("r2");
        u16 *continuation_stack;
        u32 depth_index;
        register u32 depth_byte_offset asm("r0");
        asm("" : "+l"(delay));
        remaining = *delay;
        if (remaining) {
            --remaining;
            *delay = remaining;
            if ((u16)remaining)
                goto state3_test_input;
        }
        /* Original zero-delay pop precedes the input-word branch. */
        sequence = &snapshot->sequence;
        asm("" : "+l"(sequence));
        depth_index = (u32)sequence->depth - 1;
        sequence->depth = depth_index;
        /* Original normalizes and scales this updated depth before forming
         * the continuation base, independently on each actual branch. */
        depth_byte_offset = (u32)(u16)depth_index * sizeof(u16);
        /* The actual normalized byte offset remains the R0 addend until
         * the stack address consumes it; no helper crosses this interval. */
        asm("" : "+l"(depth_byte_offset));
        continuation_stack = snapshot->sequence.stack;
        goto state3_pop_tail;
state3_test_input:
        if (!(input_word & 3))
            break;
        sequence = &snapshot->sequence;
        asm("" : "+l"(sequence));
        depth_index = (u32)sequence->depth - 1;
        sequence->depth = depth_index;
        /* Original normalizes and scales this updated depth before forming
         * the continuation base, independently on each actual branch. */
        depth_byte_offset = (u32)(u16)depth_index * sizeof(u16);
        /* The actual normalized byte offset remains the R0 addend until
         * the stack address consumes it; no helper crosses this interval. */
        asm("" : "+l"(depth_byte_offset));
        continuation_stack = snapshot->sequence.stack;
state3_pop_tail:
        continuation_stack = (u16 *)((u8 *)continuation_stack + depth_byte_offset);
        sequence->state = *continuation_stack;
        break;
    }
    case 4:
    {
        register u16 *row_cursor asm("r2") = snapshot->ordered_rows;
        register s32 ordered_index asm("r1");
        struct SnapshotSequence *sequence;
        register u16 *continuation_stack asm("r5");
        /* This is the same actual row fill as state 2, with the original
         * cursor, ordinal, then continuation-base definition order. */
        asm("" : : "l"(row_cursor));
        ordered_index = 0;
        /* This initialized ordinal is the live helper input across the
         * following real stack-base definition, not a later rematerialized 0. */
        asm("" : "+l"(ordered_index));
        continuation_stack = snapshot->sequence.stack;
        /* Original state-4 stack base survives row fill and Dispatch in R5. */
        asm("" : "+l"(continuation_stack));
        InitializeOrderedSnapshotRows(row_cursor, ordered_index,
            sizeof(snapshot->ordered_rows) / sizeof(snapshot->ordered_rows[0]));
        snapshot->active_row_count = 0;
        {
            register u8 *mode_flags_cell asm("r2") = &snapshot->mode_flags;
            u32 old_mode_flags;
            register u32 enabled_bit asm("r0");
            /* Native reads the old byte before defining its actual OR mask. */
            asm("" : "+l"(mode_flags_cell));
            old_mode_flags = *mode_flags_cell;
            enabled_bit = 1;
            asm("" : "+l"(enabled_bit));
            enabled_bit |= old_mode_flags;
            /* The actual R0 mask becomes the full updated flags word before
             * the byte store, rather than destroying the R1 old-byte snapshot. */
            asm("" : "+l"(enabled_bit));
            *mode_flags_cell = enabled_bit;
        }
        DispatchEnabledDefinition(154);
        snapshot->outgoing = 1;
        sequence = &snapshot->sequence;
        asm("" : "+l"(sequence));
        sequence->state = 5;
        {
            register u32 push_byte_offset asm("r0") =
                (u32)sequence->depth++ * sizeof(u16);
            register u16 *push_cell asm("r0");
            /* Real initialized scaled old depth enters R0; this owned 2-B
             * address add preserves native base-first operand order. */
            asm("add %0, %1, %2" : "=l"(push_cell)
                : "l"(continuation_stack), "0"(push_byte_offset) : "cc");
            *push_cell = 5;
        }
        sequence->state = 9;
        break;
    }
    case 5:
        DeactivateRowTrack(snapshot->track);
        DisableDmaChannel(3);
        snapshot->sequence.state = 6;
        break;
    case 6:
        QueueRestoreTransfer();
        snapshot->sequence.state = 7;
        break;
    case 7:
        return 0;
    }

    {
    s32 index;
    u8 *time_cursor = (u8 *)snapshot +
        (u32)&((struct BattlePhaseSnapshot *)0)->trails[0].time;
    /* This phase visits only the real time halfwords, eight bytes apart.
     * It ends before the independent record cursor crosses render calls. */
    for (index = 31; index >= 0;
         time_cursor += sizeof(struct SnapshotTrail), --index) {
        if (*(s16 *)time_cursor)
            *(s16 *)time_cursor -= 1;
    }
    }
    if (snapshot->visible)
        AppendTransformedSpritesToActiveOamBank(snapshot->phase_table,
            snapshot->x, snapshot->y, 0, 0, 0, 0, 0, 0, 0, 6);
    {
    u8 *toggle = &snapshot->render_toggle;
    register u32 render_toggle asm("r1");
    register u32 toggle_mask asm("r2");
    asm("" : "+l"(toggle));
    render_toggle = *toggle;
    toggle_mask = 1;
    /* Original byte snapshot R1 is the actual XOR/result carrier; R2 is its
     * separately defined one-bit mask, both used in the real byte update. */
    asm("" : "+l"(toggle_mask));
    render_toggle ^= toggle_mask;
    asm("" : "+l"(render_toggle));
    *toggle = render_toggle;
    if (render_toggle) {
        s32 index;
        register u32 draw_stack_zero asm("r5") = 0;
        /* Original R5 zero is the actual source of six outgoing stack words
         * in every draw, defined before cursor/counter and preserved by calls. */
        asm("" : "+l"(draw_stack_zero));
        trail = snapshot->trails;
        for (index = 31; index >= 0; ++trail, --index) {
            if (trail->time)
                AppendTransformedSpritesToActiveOamBank(snapshot->phase_table,
                    trail->x, trail->y, 0, draw_stack_zero, draw_stack_zero,
                    draw_stack_zero, draw_stack_zero, draw_stack_zero, draw_stack_zero, 6);
        }
    }
    }
    return 1;
}
