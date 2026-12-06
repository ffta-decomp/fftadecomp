#include "abi/project/headers-058c955019718527-raw/080aa894_types.h"

/* The three original clamps all use action+4, not the actor at action+0.
 * The unused result in state 3 has no numerical Boolean consumer. */
static inline u32 step_vertical(VerticalMotion *motion)
{
    motion->height = (s32)((u32)motion->height + (u32)motion->speed);
    motion->speed = (s32)((u32)motion->speed - 153u);
    if (motion->target >= motion->height && motion->speed <= 0) {
        motion->height = motion->target;
        return 0;
    }
    return 1;
}

/* Whole original [080AA894,080AADBA), including the five-way dispatch.
 * dispatch_word is unused; effect_owner is the actual incoming R3 value. */
u32 BattleRuntimeCallback_000AA894(MotionAction *action, MotionActor *unit,
                                 u32 dispatch_word, void *effect_owner)
{
    s8 first_direction;
    s8 second_direction;

    switch (action->state) {
    case 0: {
        s32 height;
        MotionActor *destination;

        action->flags |= 2;
        action->actor->flags &= ~1u;
        WriteDirectionStep(action->direction,&action->step_x,&action->step_y);
        /* Each original destination root is captured before its unit/step
         * arithmetic; reload the root again for the second coordinate. */
        destination = action->actor;
        destination->x = (u16)(((u32)(((s16)unit->x >> 5) - action->step_x * 3) << 5) + 16);
        destination = action->actor;
        destination->y = (u16)(((u32)(((s16)unit->y >> 5) - action->step_y * 3) << 5) + 16);
        action->target_x = (u16)(((u32)(((s16)unit->x >> 5) - action->step_x * 6) << 5) + 16);
        action->target_y = (u16)(((u32)(((s16)unit->y >> 5) - action->step_y * 6) << 5) + 16);
        action->motion.target = (s32)((u32)(s32)(s16)unit->height << 8);
        height = (s32)((u32)((s16)unit->height - 48) << 8);
        action->motion.height = height;
        action->motion.speed = 0x600;
        action->actor->height = (s16)(height >> 8);
        SetActionAnimation(action->actor,3,action->direction,0);
        {
            s32 signed_step = action->step_x;
            /* Actual native SI producer before NEG and byte narrowing.  The
             * initialized read/write operand emits no instruction. */
            __asm__("" : "+r"(signed_step));
            action->step_x = -signed_step;
        }
        {
            s32 signed_step = action->step_y;
            /* Actual native SI producer before NEG and byte narrowing.  The
             * initialized read/write operand emits no instruction. */
            __asm__("" : "+r"(signed_step));
            action->step_y = -signed_step;
        }
        action->state = 1;
        break;
    }
    case 1: {
        u32 moving;

        moving = step_vertical(&action->motion);
        action->actor->height = (s16)(action->motion.height >> 8);
        AdvanceMotionXY(action,4);
        if (moving != 0)
            break;
        SetActionAnimation(action->actor,4,action->direction,0);
        action->effect_x = action->actor->x;
        action->effect_height = action->actor->height;
        action->effect_y = action->actor->y;
        action->effect_kind = 3;
        action->effect_parameter = 3;
        AdmitProjectedEffect(effect_owner,action->effect_x,action->effect_height,
                             action->effect_y,action->effect_kind,3);
        PlayActionSound(145);
        action->delay = 1;
        action->state = 2;
        break;
    }
    case 2:
        if ((s16)action->delay > 0) {
            action->delay--;
            break;
        }
        action->flags |= 2;
        action->actor->flags &= ~1u;
        WriteDirectionStep(action->direction,&action->step_x,&action->step_y);
        action->target_x = (u16)(((u32)(((s16)unit->x >> 5) - action->step_x) << 5) + 16);
        action->target_y = (u16)(((u32)(((s16)unit->y >> 5) - action->step_y) << 5) + 16);
        action->motion.target = (s32)((u32)(s32)(s16)unit->height << 8);
        action->motion.speed = 0x800;
        action->actor->height = (s16)(action->motion.height >> 8);
        SetActionAnimation(action->actor,7,action->direction,action->animation_frames[0]);
        action->state = 3;
        break;
    case 3: {
        s32 query;

        query = QueryActionFrame(action->actor);
        if (query == 0) {
            if (action->special_mode == 0) {
                EmitCoordinateEffect(0,(s16)unit->x,(s16)unit->height,(s16)unit->y,21);
                PlayActionCue(2,141);
            } else {
                SelectActionFrame(action->animation_frames[action->frame_index]);
                SetActionAnimation(unit,5,unit->direction,0);
                SetActorDisplayFlags(unit,0,0x8000);
                CompareActorDirections(action->actor->direction,unit->direction,
                                       &first_direction,&second_direction);
                if (first_direction != 0)
                    SetActorDisplayFlags(unit,0,0x200);
                if (second_direction != 0)
                    SetActorDisplayFlags(unit,0,0x400);
                /* Each modulo return dies at this actual coordinate store;
                 * there is no shared random-offset variable across the calls. */
                action->effect_x = (u16)(unit->x - action->step_x *
                    SignedRemainder((s16)ActionRandom(),17));
                action->effect_height = (u16)(SignedRemainder((s16)ActionRandom(),17)
                    + 8 + unit->height);
                action->effect_y = (u16)(unit->y - action->step_y *
                    SignedRemainder((s16)ActionRandom(),17));
                action->effect_kind = 1;
                action->effect_parameter = 0;
                AdmitProjectedEffect(effect_owner,action->effect_x,action->effect_height,
                                     action->effect_y,action->effect_kind,query);
            }
            /* This increment belongs only to the query==0 paths. */
            action->frame_index++;
            if (action->frame_count > action->frame_index)
                SetActionAnimation(action->actor,7,action->direction,
                                   action->animation_frames[action->frame_index]);
        }
        step_vertical(&action->motion);
        action->actor->height = (s16)(action->motion.height >> 8);
        AdvanceMotionXY(action,4);
        if (ActionAnimationFinished(action->actor) != 0) {
            s32 height;

            SetActionAnimation(action->actor,3,action->direction,0);
            action->motion.target = (s32)((u32)((s16)unit->height - 48) << 8);
            height = (s32)((u32)(s32)(s16)unit->height << 8);
            action->motion.height = height;
            action->motion.speed = 0x900;
            action->actor->height = (s16)(height >> 8);
            {
            s32 signed_step = action->step_x;
            /* Actual native SI producer before NEG and byte narrowing.  The
             * initialized read/write operand emits no instruction. */
            __asm__("" : "+r"(signed_step));
            action->step_x = -signed_step;
        }
            {
            s32 signed_step = action->step_y;
            /* Actual native SI producer before NEG and byte narrowing.  The
             * initialized read/write operand emits no instruction. */
            __asm__("" : "+r"(signed_step));
            action->step_y = -signed_step;
        }
            action->state = 4;
        }
        break;
    }
    case 4: {
        s32 x, y;
        u32 moving;
        register const s8 *component __asm__("r2");

        /* Original 080AAD30/080AAD46 defines this short address in R2;
         * R0 is the signed result.  Equal base/result registers make the
         * pinned Thumb backend emit LDRB/LSL/ASR instead of MOV0/LDRSB. */
        component = &action->step_x;
        __asm__("" : "+r"(component));
        x = *component;
        if (x != 0)
            action->actor->x += x * 4;
        component = &action->step_y;
        __asm__("" : "+r"(component));
        y = *component;
        if (y != 0)
            action->actor->y += y * 4;
        moving = step_vertical(&action->motion);
        action->actor->height = (s16)(action->motion.height >> 8);
        if (moving != 0)
            break;
        action->actor->flags |= 1;
        action->flags = 0;
        return 0;
    }
    }
    return 1;
}
