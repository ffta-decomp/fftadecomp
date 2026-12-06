/* Original ROM callback AA29C..AA892. Retains worker6 C03 operation/ABI
 * reconstruction; worker11 continuation models the three physical motion
 * words directly without retaining a derived nested-record pointer. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* Views of the registered 0x18c-byte entry and its actor. Offsets are
 * established by this callback, A9940 and the selected actor helpers. */
struct Actor {
    void *unit;
    u32 unknown04;
    u16 x;
    s16 height;
    u16 z;
    u8 unknown0e[0x1f - 0x0e];
    s8 direction;
    u8 unknown20[0x30 - 0x20];
    u32 flags;
};

struct VerticalMotion {
    s32 velocity;
    s32 height;
    s32 target;
};

/* Arithmetic view of the same two signed byte fields and their two padding
 * bytes. Normal byte/OUT accesses retain their native addressable type. */
struct SignedStepByte {
    signed int value:8;
} __attribute__((packed));

struct MotionEntry {
    struct Actor *actor;
    s32 velocity;
    s32 height;
    s32 target;
    u8 unknown10[0x22 - 0x10];
    s16 delay;
    u8 unknown24[0x36 - 0x24];
    u16 item;
    u8 unknown38[0x3e - 0x38];
    s8 direction;
    u8 unknown3f;
    u8 flags;
    u8 unknown41[0xf4 - 0x41];
    s16 effect_x;
    s16 effect_height;
    s16 effect_z;
    u8 unknownfa[2];
    u8 effect_a;
    u8 effect_b;
    u8 unknownfe[0x132 - 0xfe];
    s8 dx;
    s8 dz;
    u8 unknown134[2];
    u16 target_x;
    u16 target_z;
    u8 unknown13a[2];
    u16 phase;
    u8 unknown13e[0x188 - 0x13e];
    u8 special;
};

#define CHECK_OFFSET(type, member, offset) \
    typedef char check_##member[(u32)&((type *)0)->member == (offset) ? 1 : -1]
CHECK_OFFSET(struct Actor, x, 8);
CHECK_OFFSET(struct Actor, direction, 31);
CHECK_OFFSET(struct Actor, flags, 48);
CHECK_OFFSET(struct MotionEntry, velocity, 4);
CHECK_OFFSET(struct MotionEntry, height, 8);
CHECK_OFFSET(struct MotionEntry, target, 12);
CHECK_OFFSET(struct MotionEntry, delay, 0x22);
CHECK_OFFSET(struct MotionEntry, item, 0x36);
CHECK_OFFSET(struct MotionEntry, effect_x, 0xf4);
CHECK_OFFSET(struct MotionEntry, dx, 0x132);
CHECK_OFFSET(struct MotionEntry, phase, 0x13c);
CHECK_OFFSET(struct MotionEntry, special, 0x188);
typedef char check_entry_size[sizeof(struct MotionEntry) == 0x18c ? 1 : -1];
#undef CHECK_OFFSET

/* Existing helper ABIs, checked against selected source/native call setup.
 * Layout references: src/unknown/0809d66c.c, 080a8390.c, 080a9e6c.c,
 * 08099c34.c, 080e2c00.c; src/inventory/0809836c.c and 0809a570.c.
 * Imported helper implementations retain their own upstream attribution;
 * none of their bodies is compiled or claimed by this task. */
extern void RetailCall_0809d66c(s8, s8 *, s8 *);
extern void RetailCall_0809836c(struct Actor *, u16, s8, u16);
extern s32 RetailCall_080a9e6c(struct MotionEntry *, s32);
extern void RetailCall_08141520(u16);
extern void RetailCall_080e2c00(void *, s16, s16, s16, u8, u8);
extern void RetailCall_080a92e4(s32, s32, s32, s32, s32);
extern void RetailCall_08141570(s32, s32);
extern void RetailCall_080a7ec4(u32);
extern void RetailCall_0809a570(struct Actor *, u16, u16);
extern void RetailCall_080a8390(s32, s32, s8 *, s8 *);
extern u32 RetailCall_08002804(void);
extern s32 RetailCall_08142950(s32, s32);
extern s32 RetailCall_08099c34(struct Actor *);



/* Complete AA29C..AA892 callback. This is a continuation of the retained
 * sol_c recovery, reconstructed from the original operations, not the old
 * hard-register variants. Only phase 5's completed return is zero. */
u32 BattleRuntimeCallback_000AA29C(struct MotionEntry *motion,
    struct Actor *unit, u32 unused, void *effect_owner)
{
    s8 turn_a, turn_b;
    s8 landing_a, landing_b;

    switch (motion->phase) {
    case 0: {
        s8 *direction;
        s32 height;

        motion->flags |= 2;
        motion->actor->flags &= ~1u;
        direction = &motion->direction;
        RetailCall_0809d66c(*direction, &motion->dx, &motion->dz);
        motion->actor->x = (((s32)(s16)unit->x >> 5) - motion->dx) * 32 + 16;
        motion->actor->z = (((s32)(s16)unit->z >> 5) - motion->dz) * 32 + 16;
        motion->target_x = (((s32)(s16)unit->x >> 5) - motion->dx * 4) * 32 + 16;
        motion->target_z = (((s32)(s16)unit->z >> 5) - motion->dz * 4) * 32 + 16;
        motion->target = (s32)unit->height * 256;
        height = ((s32)unit->height - 48) * 256;
        motion->height = height;
        motion->velocity = 0x800;
        motion->actor->height = height >> 8;
        RetailCall_0809836c(motion->actor, 3, *direction, 0);
        ((struct SignedStepByte *)&motion->dx)->value = -((struct SignedStepByte *)&motion->dx)->value;
        ((struct SignedStepByte *)&motion->dz)->value = -((struct SignedStepByte *)&motion->dz)->value;
        motion->phase = 1;
        break;
    }
    case 1: {
        struct VerticalMotion *vertical = (struct VerticalMotion *)&motion->velocity;
        register s32 moving asm("r8");

        vertical->height += motion->velocity;
        motion->velocity -= 153;
        if (vertical->target >= vertical->height && motion->velocity <= 0) {
            vertical->height = vertical->target;
            moving = 0;
        } else {
            moving = 1;
        }
        motion->actor->height = motion->height >> 8;
        RetailCall_080a9e6c(motion, 4);
        /* Defined on both clamp branches; original R8 survives this call. */
        asm("" : "+r"(moving));
        if (moving)
            break;
        RetailCall_0809836c(motion->actor, 4, motion->direction, 0);
        motion->delay = 4;
        motion->phase = 2;
        break;
    }
    case 2: {
        s8 *direction;

        if (motion->delay > 0) {
            motion->delay--;
            break;
        }
        motion->flags |= 2;
        motion->actor->flags &= ~1u;
        direction = &motion->direction;
        RetailCall_0809d66c(*direction, &motion->dx, &motion->dz);
        motion->target_x = ((s32)(s16)unit->x >> 5) * 32 + 16;
        motion->target_z = ((s32)(s16)unit->z >> 5) * 32 + 16;
        motion->target = (s32)unit->height * 256;
        motion->velocity = 0x1800;
        motion->actor->height = motion->height >> 8;
        RetailCall_0809836c(motion->actor, 3, *direction, 0);
        RetailCall_08141520(145);
        motion->effect_x = motion->actor->x;
        motion->effect_height = motion->actor->height;
        motion->effect_z = motion->actor->z;
        motion->effect_a = 3;
        motion->effect_b = 0;
        RetailCall_080e2c00(effect_owner, motion->effect_x, motion->effect_height,
            motion->effect_z, motion->effect_a, motion->effect_b);
        motion->phase = 3;
        break;
    }
    case 3: {
        struct VerticalMotion *vertical = (struct VerticalMotion *)&motion->velocity;
        s32 moving;
        s32 height;

        vertical->height += motion->velocity;
        motion->velocity -= 153;
        if (vertical->target >= vertical->height && motion->velocity <= 0) {
            vertical->height = vertical->target;
            moving = 0;
        } else {
            moving = 1;
        }
        motion->actor->height = motion->height >> 8;
        RetailCall_080a9e6c(motion, 4);
        if (moving)
            break;
        if (!motion->special) {
            RetailCall_080a92e4(0, (s16)unit->x, unit->height, (s16)unit->z, 21);
            RetailCall_08141570(2, 141);
        } else {
            RetailCall_080a7ec4(motion->item);
            RetailCall_0809836c(unit, 5, unit->direction, 0);
            RetailCall_0809a570(unit, 0, 0x8000);
            RetailCall_080a8390(motion->actor->direction, unit->direction, &turn_a, &turn_b);
            if (turn_a)
                RetailCall_0809a570(unit, 0, 0x200);
            if (turn_b)
                RetailCall_0809a570(unit, 0, 0x400);
            motion->effect_x = unit->x;
            {
                s32 random_height = RetailCall_08142950((s16)RetailCall_08002804(), 9) + 8;
                motion->effect_height = random_height + (u16)unit->height;
            }
            motion->effect_z = unit->z;
            motion->effect_a = 1;
            motion->effect_b = 0;
            RetailCall_080e2c00(effect_owner, motion->effect_x, motion->effect_height,
                motion->effect_z, motion->effect_a, moving);
        }
        RetailCall_0809836c(motion->actor, 6, motion->direction, motion->item);
        motion->target = ((s32)unit->height - 96) * 256;
        height = (s32)unit->height * 256;
        motion->height = height;
        motion->velocity = 0x800;
        motion->actor->height = height >> 8;
        ((struct SignedStepByte *)&motion->dx)->value = -((struct SignedStepByte *)&motion->dx)->value;
        ((struct SignedStepByte *)&motion->dz)->value = -((struct SignedStepByte *)&motion->dz)->value;
        motion->phase = 4;
        break;
    }
    case 4: {
        s32 step;
        s32 moving;

        {
            register s8 *step_ptr asm("r2") = &motion->dx;
            /* Original short address carrier, immediately consumed by LDRSB. */
            asm("" : "+r"(step_ptr));
            step = *step_ptr;
            if (step)
                motion->actor->x += step * 2;
        }
        {
            register s8 *step_ptr asm("r2") = &motion->dz;
            /* Original short address carrier, immediately consumed by LDRSB. */
            asm("" : "+r"(step_ptr));
            step = *step_ptr;
            if (step)
                motion->actor->z += step * 2;
        }
        {
        struct VerticalMotion *vertical = (struct VerticalMotion *)&motion->velocity;
        vertical->height += motion->velocity;
        motion->velocity -= 153;
        if (vertical->target >= vertical->height && motion->velocity <= 0)
            vertical->height = vertical->target;
        }
        motion->actor->height = motion->height >> 8;
        moving = RetailCall_08099c34(motion->actor);
        if (moving)
            break;
        if (!motion->special) {
            RetailCall_080a92e4(0, (s16)unit->x, unit->height, (s16)unit->z, 21);
            RetailCall_08141570(2, 141);
        } else {
            RetailCall_080a7ec4(motion->item);
            RetailCall_0809836c(unit, 5, unit->direction, 0);
            RetailCall_0809a570(unit, 0, 0x8000);
            RetailCall_080a8390(motion->actor->direction, unit->direction, &landing_a, &landing_b);
            if (landing_a)
                RetailCall_0809a570(unit, 0, 0x200);
            if (landing_b)
                RetailCall_0809a570(unit, 0, 0x400);
            motion->effect_x = unit->x - motion->dx * 16;
            {
                s32 random_height = RetailCall_08142950((s16)RetailCall_08002804(), 9) + 8;
                motion->effect_height = random_height + (u16)unit->height;
            }
            motion->effect_z = unit->z - motion->dz * 16;
            motion->effect_a = 0;
            motion->effect_b = 0;
            RetailCall_080e2c00(effect_owner, motion->effect_x, motion->effect_height,
                motion->effect_z, motion->effect_a, moving);
        }
        motion->phase = 5;
        break;
    }
    case 5: {
        s32 step;
        s32 moving;

        {
            register s8 *step_ptr asm("r2") = &motion->dx;
            /* Original short address carrier, immediately consumed by LDRSB. */
            asm("" : "+r"(step_ptr));
            step = *step_ptr;
            if (step)
                motion->actor->x += step * 2;
        }
        {
            register s8 *step_ptr asm("r2") = &motion->dz;
            /* Original short address carrier, immediately consumed by LDRSB. */
            asm("" : "+r"(step_ptr));
            step = *step_ptr;
            if (step)
                motion->actor->z += step * 2;
        }
        {
        struct VerticalMotion *vertical = (struct VerticalMotion *)&motion->velocity;
        vertical->height += motion->velocity;
        motion->velocity -= 153;
        if (vertical->target >= vertical->height && motion->velocity <= 0) {
            vertical->height = vertical->target;
            moving = 0;
        } else {
            moving = 1;
        }
        }
        motion->actor->height = motion->height >> 8;
        if (!moving) {
            motion->actor->flags |= 1;
            motion->flags = 0;
            return 0;
        }
        break;
    }
    }
    return 1;
}
