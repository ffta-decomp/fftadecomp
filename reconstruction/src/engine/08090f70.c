#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit 2b966214e8b16e1c541392f81978f5be03a9c402; src/08090F70.c; SHA256 404aad1aa59873994777569ff55c87c706b0b62235a1303641650a3f7bc09cb4; original notices retained. */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/control_flags.h"

/* Complete [0x08090F70, 0x080917F6): 2182 bytes, 941 instructions, including
 * the ten-entry jump table at 0x08090F9C and the literal pools.  A ten-phase
 * scene step: the entries fall and bounce into place, slide to their
 * definitions' columns, flash through two palette effects and drop away,
 * fading the blend weights throughout; every entry is then drawn. */

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

/* Motion values are 24.8 fixed point (func_08090264 steps them and the
 * entries take value >> 8). */
#define TO_FIXED(value) ((s32)((value) * 256.0))

typedef struct {
    const void *data;
    s16 x;
    s16 y;
    u16 tile;
    /* Passed as func_08001F34's variant, which it shifts into OAM attribute 2
     * bits 10-11, the priority; 080902CC names it so. */
    u8 priority;
    u8 count;
    u8 visible;
    u8 unknown_0D[3];
} DisplayEntry;

typedef struct {
    const void *data;
    u16 tile;
    u16 count;
    s16 x;
    u8 unknown_0A[2];
} Definition;

/* The motion record func_08090264 steps (src/08090264.c). */
typedef struct {
    s32 limit;
    s32 velocity;
    s32 unknown_08;
    s32 value;
    s32 acceleration;
    s8 stop_at_turn;
    u8 unknown_15[3];
} MotionState;

typedef struct {
    u8 *first;
    u8 *second;
    const Definition *definitions;
    DisplayEntry entries[15];
    MotionState horizontal[15];
    MotionState vertical[15];
    void *effect1;
    void *effect2;
    u8 fade;
    u8 stage;
    u8 unknown_3D6[2];
    s8 timer;
    u8 unknown_3D9[0x57];
    u16 phase;
} DisplayState;

typedef struct RequestNode RequestNode;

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
extern void *func_08147D2C(u16 first, u16 count, u16 duration, const void *colors);
extern void func_081416DC(u16 value);
extern u32 func_081485D4(void *effect);
extern void *func_081484CC(void *effect);
/* u8, where src/08090264.c returns s32: both tested calls narrow the result
 * (lsls #24 at 0x0809122A, 0x0809123A); it returns 0 or 1, and the u8
 * retype of the callee stays identical. */
extern u8 func_08090264(MotionState *state);
extern u32 func_08002804(void);
extern void func_08000B20(RequestNode *entry, u16 first, u32 second, u16 count);
extern void func_08001F34(const void *source, s32 x, s32 y, u8 variant,
                          u8 flip_x, u8 flip_y, u8 flag_28, u8 flag_29,
                          u32 value, u8 mode, u32 transform);

/* An inlined copy of func_08092210 (src/08092210.c); src/08091BB0.c
 * inlines the same helper. */
static inline void ResetTiles(void)
{
    func_08000B20(&data_0200F47C, 0, data_030008B0.destination, 0x400);
}

s32 func_08090F70(DisplayState *state)
{
    switch (state->phase) {
    case 0:
        func_08022854(state->first);
        func_08022854(state->second);
        state->first = 0;
        state->second = 0;
        func_08141748(4);
        state->timer = 0;
        state->phase = 1;
        break;
    case 1:
        if (state->timer < 60) {
            state->timer++;
            break;
        }
        state->timer = 0;
        state->phase = 2;
        break;
    case 2: {
        s32 i;

        if (state->timer < 24) {
            state->timer++;
            break;
        }
        state->timer = 0;
        g_control_flags_03000940.bldcnt_lo = 0x40;
        g_control_flags_03000940.bldcnt_hi = 0x3F;
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 16;
        for (i = 0; i < data_0200F498; i++) {
            DisplayEntry *entry = &state->entries[i];
            MotionState *horizontal = &state->horizontal[i];
            MotionState *vertical = &state->vertical[i];

            horizontal->limit = TO_FIXED(data_0200F4A0 * 8 - 16);
            horizontal->velocity = TO_FIXED((i + 1) * 2.0);
            horizontal->value = TO_FIXED(data_0200F4A0 * 8 + i * 4);
            horizontal->acceleration = TO_FIXED((i + 1) * -0.05);
            horizontal->stop_at_turn = 0;
            vertical->limit = TO_FIXED(data_0200F4A4 * 8);
            vertical->velocity = TO_FIXED(-6.0);
            vertical->value = TO_FIXED(data_0200F4A4 * 8 - i * 6);
            vertical->acceleration = TO_FIXED(0.7);
            vertical->stop_at_turn = 0;
            entry->x = horizontal->value >> 8;
            entry->y = vertical->value >> 8;
            entry->visible = 1;
            entry->priority = 1;
        }
        state->fade = 0;
        state->effect1 = func_08147D2C(0x160, 16, 64, func_080CBABC(14));
        func_081416DC(6);
        state->phase = 3;
        break;
    }
    case 3: {
        s32 moving = 0;
        s32 i;

        if (state->fade < 16) {
            state->fade++;
            g_control_flags_03000940.bldalpha_lo = state->fade;
            g_control_flags_03000940.bldalpha_hi = 16 - state->fade;
        }
        for (i = 0; i < data_0200F498; i++) {
            DisplayEntry *entries = state->entries;
            MotionState *horizontal = state->horizontal;
            MotionState *vertical = state->vertical;

            if (func_08090264(&horizontal[i]))
                moving = 1;
            if (!func_08090264(&vertical[i])) {
                s32 speed;

                state->vertical[i].velocity =
                    -state->vertical[i].velocity + state->vertical[i].velocity / 4;
                speed = state->vertical[i].velocity;
                if (speed < 0)
                    speed = -speed;
                if (speed < 512)
                    state->vertical[i].velocity = 0;
            }
            entries[i].x = horizontal[i].value >> 8;
            entries[i].y = vertical[i].value >> 8;
            if (state->fade >= 16)
                entries[i].priority = 0;
        }
        if (moving)
            break;
        for (i = 0; i < data_0200F49C; i++)
            state->entries[i].y = data_0200F4A4 * 8;
        for (i = data_0200F498; i < data_0200F49C; i++) {
            state->entries[i].x = data_0200F4A0 * 8 + state->definitions[i].x;
            state->entries[i].visible = 1;
            state->entries[i].priority = 1;
        }
        if (!func_081485D4(state->effect1))
            break;
        func_081484CC(state->effect1);
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 16;
        state->fade = 0;
        state->stage = 0;
        state->phase = 4;
        break;
    }
    case 4: {
        s32 moving = 0;
        s32 i;
        s32 distance;
        s32 step;

        if (state->fade < 16) {
            state->fade++;
            g_control_flags_03000940.bldalpha_lo = state->fade;
            g_control_flags_03000940.bldalpha_hi = 16 - state->fade;
        }
        for (i = 0; i < data_0200F498; i++) {
            distance = data_0200F4A0 * 8 + state->definitions[i].x - state->entries[i].x;
            step = distance / 4;
            if (distance != 0) {
                moving = 1;
                if (step == 0)
                    step = distance / (distance < 0 ? -distance : distance);
                state->entries[i].x += step;
            }
        }
        if (moving)
            break;
        g_control_flags_03000940.display |= 0x400;
        g_control_flags_03000940.bldcnt_lo = 0x44;
        g_control_flags_03000940.bldcnt_hi = 0x3B;
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 16;
        state->fade = 0;
        for (i = 0; i < data_0200F49C; i++)
            state->entries[i].priority = 0;
        state->effect1 = func_08147D2C(0x160, 16, 32, func_080CBABC(15));
        state->effect2 = func_08147D2C(0x60, 16, 32, func_080CBABC(15));
        state->stage = 1;
        state->phase = 5;
        break;
    }
    case 5:
        if (state->fade < 16) {
            s32 blend;

            state->fade++;
            blend = state->fade;
            if (blend > 16)
                blend = 16;
            g_control_flags_03000940.bldalpha_lo = blend;
            blend = 16 - state->fade;
            if (blend < 13)
                blend = 13;
            g_control_flags_03000940.bldalpha_hi = blend;
        }
        switch (state->stage) {
        case 1:
        case 3:
            if (!func_081485D4(state->effect1))
                break;
            if (!func_081485D4(state->effect2))
                break;
            func_081484CC(state->effect1);
            func_081484CC(state->effect2);
            state->stage++;
            break;
        case 2:
            state->effect1 = func_08147D2C(0x160, 16, 32, func_080CBABC(14));
            state->effect2 = func_08147D2C(0x60, 16, 32, func_080CBABC(14));
            state->stage++;
            break;
        default:
            state->fade = 0;
            state->phase = 6;
            break;
        }
        break;
    case 6:
        if (++state->fade < 48)
            break;
        state->fade = 0;
        state->phase = 7;
        break;
    case 7: {
        s32 i;
        s32 j;

        if (state->fade < 16) {
            state->fade++;
            g_control_flags_03000940.bldalpha_lo = 16 - state->fade;
            break;
        }
        g_control_flags_03000940.display &= ~0x400;
        ResetTiles();
        for (j = 0; j < data_0200F49C; j++)
            state->entries[j].priority = 1;
        g_control_flags_03000940.bldcnt_lo = 0x40;
        g_control_flags_03000940.bldcnt_hi = 0x3F;
        g_control_flags_03000940.bldalpha_lo = 16;
        g_control_flags_03000940.bldalpha_hi = 0;
        state->fade = 0;
        for (i = 0; i < data_0200F49C; i++) {
            DisplayEntry *entry = &state->entries[i];
            MotionState *vertical = &state->vertical[i];

            vertical->limit = TO_FIXED(160);
            vertical->velocity = TO_FIXED(-((s16)func_08002804() % 5));
            vertical->value = TO_FIXED(data_0200F4A4 * 8);
            vertical->acceleration = TO_FIXED(0.7);
            vertical->stop_at_turn = 0;
            entry->y = vertical->value >> 8;
            entry->visible = 1;
            entry->priority = 1;
        }
        state->phase = 8;
        break;
    }
    case 8: {
        s32 i;

        for (i = 0; i < data_0200F49C; i++) {
            MotionState *vertical = &state->vertical[i];

            func_08090264(vertical);
            if (i < data_0200F49C / 2)
                state->entries[i].x--;
            else
                state->entries[i].x++;
            state->entries[i].y = vertical->value >> 8;
        }
        if (state->fade < 16) {
            state->fade++;
            g_control_flags_03000940.bldalpha_lo = 16 - state->fade;
            g_control_flags_03000940.bldalpha_hi = state->fade;
        } else {
            state->phase = 9;
        }
        break;
    }
    case 9:
        return 0;
    }

    {
        s32 i;

        for (i = 0; i < ARRAY_COUNT(state->entries); i++) {
            /* Entry 0 is clamped on every pass, never entry i
             * (0x080917A6-0x080917B2); 080902CC's draw loop does the same. */
            if (state->entries[0].y > 159)
                state->entries[0].y = 160;
            if (state->entries[i].visible) {
                DisplayEntry *entry = &state->entries[i];

                func_08001F34(entry->data, entry->x, entry->y, entry->priority,
                              0, 0, 0, 0, entry->tile, 0, entry->count);
            }
        }
    }
    return 1;
}
