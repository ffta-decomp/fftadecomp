#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit 2b966214e8b16e1c541392f81978f5be03a9c402; src/080902CC.c; SHA256 bc4e9664d34db59e5fa31b15a77265b6004551e9772006e1ab770532ab8d79c9; original notices retained. */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/control_flags.h"

/* Complete [0x080902CC, 0x08090A80): 1972 bytes, including the nine-entry
 * jump table and literal pools.
 *
 * A nine-phase title effect over the fourteen sprite entries that
 * 08090A80 sets up: the entries slide in from both sides one at a time,
 * shake in place while two palette fades run, then fall off the bottom of
 * the screen as the blend fades out. */

typedef struct PaletteTransition PaletteTransition;
typedef struct RequestNode RequestNode;

typedef struct {
    const void *data;
    u16 tile;
    u16 count;
    s16 x;
    u16 unknown_0A;
} Definition;

typedef struct {
    const void *data;
    s16 x;
    s16 y;
    u16 tile;
    u8 priority;
    u8 count;
    u8 visible;
    u8 unknown_0D[3];
} DisplayEntry;

typedef struct {
    s32 limit;
    s32 velocity;
    s32 unknown_08;
    s32 value;
    s32 acceleration;
    s8 stop_at_turn;
} MotionState;

typedef struct {
    u8 *first;
    u8 *second;
    const Definition *definitions;
    DisplayEntry entries[14];
    MotionState motion[14];
    s8 timer;
    u8 unknown_23D[3];
    s8 left;
    s8 right;
    u8 ticks;
    u8 subticks;
    u8 stage;
    u8 unknown_245[3];
    PaletteTransition *first_fade;
    PaletteTransition *second_fade;
    u8 unknown_250[0x54];
    u16 phase;
} DisplayState;

typedef struct {
    u8 unknown_00[0x14];
    u32 destination;
} TransferState;

extern s8 data_0200F498;
extern s8 data_0200F49C;
extern s8 data_0200F4A0;
extern s8 data_0200F4A4;
extern RequestNode data_0200F47C;
extern TransferState data_030008B0;

extern void func_08022854(u8 *object);
extern void func_08141748(u16 interval);
extern u8 *func_080CBABC(u32 index);
extern PaletteTransition *func_08147D2C(u16 start, u16 count, u16 duration,
                                        const void *source);
extern void func_081416DC(u16 value);
extern u32 func_081485D4(void *handle);
extern void *func_081484CC(void *handle);
/* u16, where src/08002804.c returns u32: the unsigned draw is narrowed
 * before its & 1 (lsls/lsrs #16 at 0x080906CC-0x080906CE); u32 differs by
 * 996 bytes. */
extern u16 func_08002804(void);
extern void func_08000B20(RequestNode *entry, u16 first, u32 second, u16 count);
extern void func_08001F34(const void *source, s32 x, s32 y, u8 variant,
                          u8 flip_x, u8 flip_y, u8 flag_28, u8 flag_29,
                          u32 value, u8 mode, u32 transform);

/* An inlined copy of func_08092210 (src/08092210.c), as src/08091BB0.c
 * inlines it: the ROM loads the r3 count at 0x080908BA after r1, as it
 * does in 08091BB0 (0x08091D84) and unlike the out-of-line copy. */
static inline void ResetTiles(void)
{
    func_08000B20(&data_0200F47C, 0, data_030008B0.destination, 0x400);
}

/* Moves COORD by a random -1, 0 or +1 with a 40% chance.  The ROM repeats
 * the block for x (0x08090696..0x080906F4) and y (0x080906F6..0x08090740);
 * in both it takes the store address (0x080906AC, 0x0809070C mov r8, r6)
 * before drawing the magnitude and reads the coordinate between the two
 * draws, which is the order of this sequence expression. */
#define RANDOM_SIGNED(amount, range)                                      \
    ((amount) = (s16)func_08002804() % (range),                           \
     func_08002804() % 2 ? -(amount) : (amount))

#define JITTER(coord)                                                     \
    do {                                                                  \
        if ((s16)func_08002804() % 101 < 40)                              \
            (coord) += RANDOM_SIGNED(amount, 2);                          \
    } while (0)

u8 func_080902CC(DisplayState *state)
{
    u32 i;

    switch (state->phase) {
    case 0:
        func_08022854(state->first);
        func_08022854(state->second);
        state->first = 0;
        state->second = 0;
        func_08141748(4);
        state->phase = 1;
        break;
    case 1:
        if (state->timer > 59) {
            state->timer = 0;
            state->phase = 2;
        } else {
            state->timer++;
        }
        break;
    case 2:
        if (state->timer <= 23) {
            state->timer++;
        } else {
            int j;

            state->timer = 0;
            for (j = 0; j < data_0200F498; j++) {
                state->entries[j].x = -32;
                state->entries[j].y = data_0200F4A4 * 8;
                state->entries[j].visible = 1;
                state->entries[j].priority = 0;
            }
            for (j = data_0200F498; j < data_0200F49C; j++) {
                state->entries[j].x = 272;
                state->entries[j].y = data_0200F4A4 * 8;
                state->entries[j].visible = 1;
                state->entries[j].priority = 0;
            }
            state->right = data_0200F498;
            state->first_fade = func_08147D2C(352, 16, 128, func_080CBABC(16));
            state->left = data_0200F498 - 1;
            state->phase = 3;
            func_081416DC(3);
        }
        break;
    case 3: {
        int j;
        int distance;
        int step;
        int moving;

        j = state->left;
        moving = 0;
        distance = data_0200F4A0 * 8 + state->definitions[j].x - state->entries[j].x;
        step = distance / (data_0200F498 - j + 4);
        if (step == 0)
            step = distance / (distance < 0 ? -distance : distance);
        state->entries[j].x += step;
        if (distance == 0 && state->left >= 0)
            state->left--;
        if (state->left >= 0)
            moving = 1;

        j = state->right;
        distance = data_0200F4A0 * 8 + state->definitions[j].x - state->entries[j].x;
        step = distance / (j - data_0200F498 + 4);
        if (step == 0)
            step = distance / (distance < 0 ? -distance : distance);
        state->entries[j].x += step;
        if (distance == 0 && state->right < data_0200F49C)
            state->right++;
        if (state->right < data_0200F49C)
            moving = 1;
        if (moving)
            break;

        g_control_flags_03000940.display |= 0x400;
        g_control_flags_03000940.bldcnt_lo = 0x44;
        g_control_flags_03000940.bldcnt_hi = 0x3B;
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 16;
        state->ticks = 0;
        if (func_081485D4(state->first_fade)) {
            func_081484CC(state->first_fade);
            state->stage = 1;
            state->first_fade = func_08147D2C(352, 16, 64, func_080CBABC(17));
            state->second_fade = func_08147D2C(96, 16, 64, func_080CBABC(17));
            state->phase = 4;
        }
        break;
    }
    case 4: {
        int j;
        int level;
        int amount;

        if (state->ticks < 16) {
            state->ticks++;
            level = state->ticks;
            if (level > 8)
                level = 8;
            g_control_flags_03000940.bldalpha_lo = level;
            level = 16 - state->ticks;
            if (level <= 8)
                level = 9;
            g_control_flags_03000940.bldalpha_hi = level;
        }
        for (j = 0; j < data_0200F49C; j++) {
            state->entries[j].x = data_0200F4A0 * 8 + state->definitions[j].x;
            state->entries[j].y = data_0200F4A4 * 8;
            JITTER(state->entries[j].x);
            JITTER(state->entries[j].y);
        }
        switch (state->stage) {
        case 1:
        case 3:
            if (func_081485D4(state->first_fade) && func_081485D4(state->second_fade)) {
                func_081484CC(state->first_fade);
                func_081484CC(state->second_fade);
                state->stage++;
            }
            break;
        case 2:
            state->first_fade = func_08147D2C(352, 16, 64, func_080CBABC(16));
            state->second_fade = func_08147D2C(96, 16, 64, func_080CBABC(16));
            state->stage++;
            break;
        default: {
            int k;

            for (k = 0; k < data_0200F49C; k++) {
                state->entries[k].x = data_0200F4A0 * 8 + state->definitions[k].x;
                state->entries[k].y = data_0200F4A4 * 8;
            }
            state->ticks = 0;
            state->phase = 5;
            break;
        }
        }
        break;
    }
    case 5:
        if (++state->ticks > 199)
            state->phase = 6;
        break;
    case 6: {
        int level;

        if (++state->subticks > 3) {
            state->subticks = 0;
            level = g_control_flags_03000940.bldalpha_lo - 1;
            if (level < 0)
                level = 0;
            g_control_flags_03000940.bldalpha_lo = level;
            if (level == 0) {
                g_control_flags_03000940.display &= ~0x400;
                ResetTiles();
                state->phase = 7;
            }
        }
        break;
    }
    case 7: {
        int j;

        g_control_flags_03000940.bldcnt_lo = 0x40;
        g_control_flags_03000940.bldcnt_hi = 0x3F;
        for (j = 0; j < data_0200F49C; j++) {
            state->motion[j].value = state->entries[j].y * 256.0;
            /* 0x08090942: rsbs, then adds #0xcc. */
            state->motion[j].velocity = -((s16)func_08002804() % 129) + 204;
            state->entries[j].priority = 1;
        }
        state->ticks = 0;
        g_control_flags_03000940.bldalpha_lo = 16;
        g_control_flags_03000940.bldalpha_hi = 0;
        state->subticks = 0;
        state->phase = 8;
        break;
    }
    case 8: {
        int j;

        if (++state->subticks > 4) {
            state->ticks++;
            state->subticks = 0;
        }
        /* The ROM walks the motion records from their start (0x080909D2
         * adds r2, #0xec), reading velocity at +4 through the record
         * address. */
        for (j = 0; j < data_0200F49C; j++)
            state->entries[j].y =
                (state->motion[j].value += (state->motion + j)->velocity) >> 8;
        if (state->ticks > 16)
            return 0;
        g_control_flags_03000940.bldalpha_lo = 16 - state->ticks;
        g_control_flags_03000940.bldalpha_hi = state->ticks;
        break;
    }
    }

    /* The clamp tests entry 0 on every pass (0x08090A28..0x08090A32), as
     * 08090F70's loop does (0x080917A6..0x080917B2), and the draw is its
     * text: every field is addressed from the entry pointer (0x08090A3A
     * ldr r0, [r5, #0xc]). */
    for (i = 0; i < 14; i++) {
        if (state->entries[0].y > 159)
            state->entries[0].y = 160;
        if (state->entries[i].visible) {
            DisplayEntry *entry = &state->entries[i];

            func_08001F34(entry->data, entry->x, entry->y, entry->priority,
                          0, 0, 0, 0, entry->tile, 0, entry->count);
        }
    }
    return 1;
}
