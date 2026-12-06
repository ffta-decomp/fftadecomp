#define ADDRESS_03002810 0x03002810
#define ADDRESS_03000940 0x03000940
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

/* Observed prefix only; padding is not a claim of the complete record size. */
struct MotionView {
    u8 flags;
    u8 reserved1[7];
    s16 signed_h8;
    u16 reserved10;
    u16 current;
    u16 target;
    s8 step;
    u8 remaining;
    u8 reserved18[123];
    u8 special;
};
struct OwnerView {
    u32 reserved0;
    struct MotionView *record;
};
extern int RetailCall_081426b8(int numerator, int denominator);

void CoreRegion_00038B58(void)
{
    struct OwnerView **slot;
    struct MotionView *initial;
    struct MotionView *tick_state;
    struct MotionView *destination;
    int displacement;
    int lower;
    int upper;
    int excess;
    int new_step;
    int cap;
    u8 special;
    register volatile u16 *mirror asm("r1");

    initial = (*(struct OwnerView **)ADDRESS_03002810)->record;
    displacement = initial->signed_h8 - initial->current;
    special = initial->special;
    slot = (struct OwnerView **)ADDRESS_03002810;
    if (special) {
        lower = 38;
        upper = 108;
    } else if (!(initial->flags & 2)) {
        lower = 38;
        upper = 124;
    } else {
        lower = 62;
        upper = 100;
    }
    if (displacement < lower) {
        struct OwnerView *left_owner;
        struct MotionView *left_target;
        excess = lower - displacement;
        left_owner = *slot;
        left_target = left_owner->record;
        left_target->target = left_target->current - excess;
        if (excess <= 3) {
            left_owner->record->remaining = excess;
            (*slot)->record->step = -1;
        } else if (excess <= 11) {
            int quotient;
            left_owner->record->remaining = excess / 2;
            destination = (*slot)->record;
            quotient = RetailCall_081426b8(excess, destination->remaining);
            /* Preserve this original fullword result phase before NEG. */
            asm("" : : "r" (quotient));
            new_step = -quotient;
            goto store_step;
        } else {
            left_owner->record->remaining = excess / 4;
            destination = (*slot)->record;
            new_step = -RetailCall_081426b8(excess, destination->remaining);
            goto store_step;
        }
    } else if (displacement > upper) {
        struct OwnerView *right_owner;
        struct MotionView *right_target;
        excess = displacement - upper;
        right_owner = *slot;
        right_target = right_owner->record;
        right_target->target = right_target->current + excess;
        if (excess <= 3) {
            right_owner->record->remaining = excess;
            (*slot)->record->step = 1;
        } else {
            if (excess <= 11)
                right_owner->record->remaining = excess / 2;
            else
                right_owner->record->remaining = excess / 4;
            destination = (*slot)->record;
            new_step = RetailCall_081426b8(excess, destination->remaining);
store_step:
            destination->step = new_step;
        }
    }
    tick_state = (*slot)->record;
    if (tick_state->remaining) {
        struct OwnerView *update_owner;
        struct MotionView *step_state;
        tick_state->remaining = tick_state->remaining - 1;
        update_owner = *slot;
        step_state = update_owner->record;
        if (step_state->remaining) {
            struct MotionView *advanced_state;
            step_state->current = step_state->current + step_state->step;
            advanced_state = update_owner->record;
            if (advanced_state->step > 0) {
                int observed_current = advanced_state->current;
                cap = 330 - upper;
                if (observed_current > cap)
                    advanced_state->current = cap;
                goto guard_wrapped;
            }
            if (advanced_state->current <= 0xf000)
                goto clamp_high;
            advanced_state->current = 0;
            advanced_state->remaining = 0;
        } else {
            step_state->current = step_state->target;
        }
    }
guard_wrapped:
    {
    struct OwnerView *guard_owner;
    struct MotionView *guard_state;
    guard_owner = *slot;
    guard_state = guard_owner->record;
    if (guard_state->current > 0xf000) {
        guard_state->current = 0;
        guard_owner->record->remaining = 0;
    }
    }
clamp_high:
    {
    struct OwnerView *cap_owner;
    struct MotionView *cap_state;
    cap_owner = *slot;
    cap_state = cap_owner->record;
    if (cap_state->current > 192) {
        cap_state->current = 192;
        cap_owner->record->remaining = 0;
    }
    }
    {
    struct OwnerView *mirror_owner;
    struct MotionView *mirror_state;
    u16 first_value;
    u16 second_value;
    mirror = (volatile u16 *)ADDRESS_03000940;
    asm("" : : "r" (mirror));
    mirror_owner = *slot;
    mirror_state = mirror_owner->record;
    first_value = mirror_state->current;
    (void)mirror[6];
    mirror[6] = first_value;
    /* Original explicitly rereads this pointer word after the mirror store. */
    mirror_state = *(struct MotionView *volatile *)&mirror_owner->record;
    second_value = mirror_state->current;
    (void)mirror[8];
    mirror[8] = second_value;
    }
}
