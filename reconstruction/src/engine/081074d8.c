#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/081074D8.c; SHA256 c75f4a310b887e3258cbcd23c1997632dc2a5bb6814f810813233461de62708f; original notices retained. */

/* Complete [0x081074D8, 0x0810781A): 834 bytes, 378 instructions.
 * Callback of func_08005B6C, created by func_0810781C with a 0x19C-byte
 * state.  Its twin is func_08107DA8: the two compile to the same code and
 * differ only in their offset table, the sprite's tile and palette, the
 * target's height offset and the closing sequence. */
typedef struct {
    u16 phase;
    u16 unknown_02;
    void *actor;
    u8 *status;
    u8 unknown_0c[8];
    u16 mode;
} Event;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unknown_06;
} Position;

typedef struct {
    u8 unknown_00[6];
    u8 mode;
    u8 unknown_07;
    u8 *status;
    u8 facing;
    u8 duration;
    u8 unknown_0e[2];
    void *object;
    s16 path_x[60];
    s16 path_y[60];
    s16 path_z[60];
    Position base;
    Position target;
    void *motion;
    Struct080DBD5C *actor_object;
    void *actor;
    void *sequence;
} State;

extern const u8 data_08149E5C[];
extern const u8 data_08507114[];
extern const u8 data_083A0D20[];

extern void *func_081443FC(void *destination, const void *source, u32 byte_count);
extern Struct080DBD5C *func_080DD47C(void *actor);
extern s8 func_080DBC88(Struct080DBD5C *object);
extern void func_080D8B7C(void *actor, s16 *x, s16 *y, s16 *z);
/* s16 x, y, z: the ROM loads the three with ldrsh for this call
 * (0x081075DE-0x081075E6); func_080D5E80 itself narrows each to s16. */
extern void *func_080D5E80(const void *header, u16 index, s16 x, s16 y, s16 z,
                           u16 tile, u8 palette);
extern void func_08010884(void *object, u8 hidden);
extern void func_0801115C(void *object, u8 visible);
extern void func_0801121C(void *object, s16 flag);
extern u16 func_08141898(u32 value);
extern s32 func_08141870(s32 numerator, s32 denominator);
extern void *func_080D6238(void *scene, const Position *from, const Position *to,
                           u16 delay, u16 duration, s16 *x, s16 *y, s16 *z,
                           u16 behavior, void *parent);
/* u8: the ROM narrows both results before testing them (lsls #24 at
 * 0x0810774C and 0x081077BC). */
extern u8 func_080D63C8(void *task);
extern u8 func_080D6478(void *task);
extern void *func_080D6530(void *task);
extern void func_080D5C20(void *task);
extern void *func_080DFD8C(const void *events, u8 count, u16 flags, u16 delay,
                           void *parent);
extern void *func_080DD4B4(void *actor, u8 index);
extern void func_080DC0BC(void *object, u8 mode);
extern u8 func_080D8858(void *actor, u16 flags);
extern void func_08011428(void *object);

/* Inlined twice here, by create and launch (the table copies at 0x081075AC
 * and 0x081076B8), and twice in the twin func_08107DA8.  Its int parameters
 * are load-bearing: with u8 ones, 12 bytes differ. */
static inline void place(int facing, int mode, const Position *base,
                         Position *out)
{
    Position table[2][4];

    func_081443FC(table, data_08149E5C, sizeof(table));
    out->x = base->x + table[mode][facing].x;
    out->y = base->y + table[mode][facing].y;
    out->z = base->z + table[mode][facing].z;
}

/* Load-bearing: spelled directly at its one use, the function is 14 bytes
 * off, and with u8 parameters 8 (agbcc swaps r8 and sb).  The twin
 * func_08107DA8 inlines the same code. */
static inline void *create(u16 facing, u16 mode, const Position *base)
{
    Position position;
    void *object;

    place(facing, mode, base, &position);
    object = func_080D5E80(data_08507114, 0, position.x, position.y,
                           position.z, 0x3E9, 6);
    func_08010884(object, 1);
    func_0801115C(object, 0);
    func_0801121C(object, -1);
    return object;
}

/* The same distance code (two square roots through func_08141898) is
 * inlined in func_081023E8 (0x08102568-0x081025BC) and func_080FDF90, and in
 * the twin func_08107DA8, each followed by its own duration clamp. */
static inline s32 distance(const Position *from, const Position *to)
{
    s16 dx = to->x - from->x;
    s16 dy = to->y - from->y;
    s16 dz = to->z - from->z;
    u32 square;
    s32 length;

    square = dx * dx;
    square += dz * dz;
    square <<= 8;
    length = func_08141898(square);
    length >>= 4;
    square = length * length;
    square += dy * dy;
    square <<= 8;
    length = func_08141898(square);
    length >>= 4;
    return length;
}

/* The duration.  Written out in the caller it compiles the same, but the
 * whole sequence (the distance, / 5, + 12, clamped to 3..0x3B) is inlined
 * again in func_081023E8 (0x08102568-0x081025DA) and in the twin
 * func_08107DA8; func_080FDF90 clamps its distance differently. */
static inline u8 travel(const Position *to, const Position *from)
{
    u8 duration = func_08141870(distance(from, to), 5);

    duration += 12;
    if (duration < 3)
        duration = 3;
    if (duration > 0x3B)
        duration = 0x3B;
    return duration;
}

/* Load-bearing: spelled directly at its one use, the function is 409 bytes
 * off.  The twin func_08107DA8 inlines the same code. */
static inline void *launch(u8 duration, u8 facing, u8 mode, void *scene,
                           s16 *x, s16 *y, s16 *z, const Position *base,
                           const Position *target, void *parent)
{
    Position from;
    Position to;

    place(facing, mode, base, &from);
    to.x = target->x;
    to.y = target->y + 0x18;
    to.z = target->z;
    return func_080D6238(scene, &from, &to, 0x30, duration, x, y, z, 0, parent);
}

u32 func_081074D8(void *task, Event *event, State *state)
{
    switch (event->phase) {
    case 0:
        state->actor = event->actor;
        state->status = event->status;
        state->mode = event->mode;
        state->actor_object = func_080DD47C(state->actor);
        func_080DBD5C(state->actor_object, &state->base.x, &state->base.y,
                      &state->base.z);
        state->facing = func_080DBC88(state->actor_object);
        func_080D8B7C(state->actor, &state->target.x, &state->target.y,
                      &state->target.z);
        state->target.y += 0x20;
        *state->status = 0;
        break;
    case 1:
        break;
    case 0x100:
        state->object = create(state->facing, state->mode, &state->base);
        state->duration = travel(&state->target, &state->base);
        state->motion = launch(state->duration, state->facing, state->mode,
                               &state->object, state->path_x, state->path_y,
                               state->path_z, &state->base, &state->target,
                               task);
        event->phase++;
        break;
    case 0x101:
        if (func_080D63C8(state->motion)) {
            *state->status = 1;
            event->phase++;
        }
        break;
    case 0x102:
        if (*state->status == 2) {
            func_0801115C(state->object, 1);
            func_080D5C20(state->motion);
            state->sequence = func_080DFD8C(data_083A0D20, 1, 4, 0, task);
            func_080DC0BC(func_080DD4B4(state->actor, 0), 0);
            event->phase++;
        }
        break;
    case 0x103:
        if (func_080D6478(state->motion)) {
            *state->status = 3;
            func_080D8858(state->actor, 0);
            event->phase++;
        }
        break;
    case 0x104:
        state->motion = func_080D6530(state->motion);
        if (state->motion == 0) {
            func_08011428(state->object);
            state->object = 0;
            *state->status = 4;
            event->phase = 2;
        }
        break;
    }
    return 0;
}
