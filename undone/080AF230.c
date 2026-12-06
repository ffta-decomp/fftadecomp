typedef unsigned char u8;typedef signed char s8;
typedef unsigned short u16;typedef signed short s16;
typedef unsigned int u32;typedef signed int s32;
struct Actor {u8 pad0[8];u16 x,height,z;u8 pad14[17];s8 direction;u8 pad32[16];u32 flags;u8 pad52[32];void *primary;};
struct Particle {s32 target_x,target_y,x,y,angle,remaining,threshold;void *sprite;u16 scale_x,scale_y,attribute;u8 mode,flags;};
struct Vertical {s32 velocity,current,target;};
struct Action {
    struct Actor *actor;s32 velocity,height,target;u8 pad16[12];struct Particle *pool;u16 capacity,countdown;
    u8 pad36[12];u16 cleared[3];u16 item;u8 pad56[2];u16 hit_sound;u8 pad60[2];s8 direction,cooldown;u8 flags,pad65[179];
    s16 effect_x,effect_height,effect_z;u8 pad250[2],effect_a,effect_b,pad254[2];
    u16 feedback_x,feedback_y,feedback_z;u8 feedback_mode,pad263[43];s8 dx,dz;u8 pad308[2];s16 target_x,target_z;u8 pad314[2];u16 state;
};
typedef void (*HandleRoutine)(void*,u32,u32,u32,u32,u32);
extern HandleRoutine const gHandleRoutine;
extern void AdvanceStep(struct Particle*);
extern u16 Random(void);
extern s32 SignedRemainder(s32,s32);
extern void Draw(void*,s32,s32,u32,s32,s32,u32,s32,u32,s32,s32,u32,s32);
extern void Project(s16,s16,s16,s16*,s16*);
extern void Emit(void*,s16,s16,s16,u32,u32);
extern void Cue(u32);
extern void Animate(struct Actor*,u16,s8,u16);
extern void ChangeFlags(struct Actor*,u16,u16);
extern u32 PollTask(void*);
extern void PublishCoordinates(void*,void*);
extern void DirectionStep(s8,s8*,s8*);
extern void *Allocate(u32);
extern void Free(void*);
extern void Clear(void*,u32,void*);
extern s32 MoveActor(void*,s32);
extern s32 PendingCode(struct Actor*);
extern u32 PollHandles(struct Actor*);
extern struct Particle *AdmitParticle(struct Particle*,s32,s32,s32,s32);
extern struct Particle *AdmitDirectedParticle(struct Particle*,s32,s32,s32,s32,s32);
extern s32 CellPolicy(struct Actor*,s32,s32);
extern void CompareDirections(s32,s32,s8*,s8*);
extern void ItemReaction(u16);
extern void ClearSecondaryHandles(struct Actor*);
#define RANDOM_MOD(n) SignedRemainder((s16)Random(),(n))
#define SHADOW ((volatile u8*)0x03000940)
#define CLEAR_CALLBACK (*(void**)0x0836D4B8)
int CoreRegion_000AF230(struct Action *action,struct Actor *other,void *task,void *sink)
{
    int pending=0;
    register u8 *flags asm("r10");
    if(action->pool!=0) {
        u16 capacity=action->capacity;
        struct Particle *particle=action->pool;
        s8 *cooldown=&action->cooldown;
        if(pending<capacity) {
            register int remaining asm("r10")=capacity;
            /* Native AF25C guard consumes the halfword snapshot; AF260 then
             * defines a fullword countdown. Preserve that separate phase. */
            asm("" : "+h"(remaining));
            do {
            if(particle->remaining==0)particle->sprite=0;
            else if(particle->sprite!=0) {
                int x,y,target_x,target_y,dx,dy;
                register int alpha asm("r5");
                AdvanceStep(particle);
                x=particle->x>>8;y=particle->y>>8;
                target_x=particle->target_x>>8;target_y=particle->target_y>>8;
                if(target_x<0 || target_y<0 || target_x>239 || target_y>159) {
                    if(x< -8 || y< -8 || x>239 || y>159){particle->sprite=0;goto next_particle;}
                } else {
                    dx=target_x-x;if(dx<0)dx=-dx;
                    dy=target_y-y;if(dy<0)dy=-dy;
                    {
                        register int distance asm("r1")=dx+dy;
                        register int shifted asm("r0");
                        asm("" : "+l"(distance));
                        shifted=distance<<8;
                        asm("" : "+l"(shifted));
                        distance=shifted>>1;
                        asm("" : "+l"(distance));
                        if(distance<=particle->threshold)particle->remaining=0;
                    }
                }
                {
                    x=particle->x>>8;y=particle->y>>8;
                    alpha=particle->angle;asm("" : "+l"(alpha));alpha=-alpha;if(alpha>255)alpha-=255;
                    Draw(particle->sprite,x,y,particle->flags,0,0,particle->attribute,2,particle->mode,(s16)particle->scale_x,(s16)particle->scale_y,({register u32 angle_arg asm("r1")=(u32)alpha<<24;asm("" : "+l"(angle_arg));angle_arg>>16;}),1);
                }
            }
        next_particle:
            remaining--;particle++;
        }while(remaining!=0);
        }
        if(*cooldown>0){(*cooldown)--;pending=1;}
        else {
            s16 projected_x,projected_y;
            register int index asm("r6");
            u16 initial_capacity;
            register struct Particle *scan_particle asm("r5");
            goto scan_particles;
        hit_particle:
            action->effect_x=other->x+RANDOM_MOD(17);
            action->effect_height=other->height+RANDOM_MOD(17)+16;
            action->effect_z=other->z+RANDOM_MOD(17);
            action->effect_a=(u8)pending;action->effect_b=(u8)pending;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,pending);
            *cooldown=8;Cue(action->hit_sound);action->flags|=16;
            Animate(other,5,other->direction,0);ChangeFlags(other,0,32768);
            goto pool_done;
        scan_particles:
            Project(other->x,other->height,other->z,&projected_x,&projected_y);
            projected_y-=8;
            scan_particle=action->pool;
            asm("" : "+l"(scan_particle));
            index=0;
            asm("" : "+l"(index));
            initial_capacity=action->capacity;
            asm("" : "+l"(initial_capacity));
            if(index<initial_capacity)do {
                if(scan_particle->sprite) {
                    register int dx asm("r2");
                    register int dy asm("r0");
                    register s32 scaled_x asm("r1");
                    register u32 shifted_y asm("r0");
                    register u32 projected_y_high asm("r3");
                    register int hit_pending asm("r2");
                    scaled_x=(s32)((u32)scan_particle->x<<8);
                    shifted_y=(u32)scan_particle->y<<8;
                    asm("" : "+l"(shifted_y));
                    projected_y_high=shifted_y>>16;
                    asm("" : "+l"(scaled_x), "+l"(projected_y_high));
                    hit_pending=1;
                    asm("" : "+l"(hit_pending));
                    pending=hit_pending;
                    dx=(scaled_x>>16)-({
                        register int x_address asm("r0")=(int)&projected_x;
                        register int zero_offset asm("r2")=0;
                        asm volatile("ldrsh %0, [%0, %2]" : "+l"(x_address) : "m"(*(const s16*)x_address), "l"(zero_offset));
                        x_address;
                    });
                    asm("" : "+l"(dx));
                    if(dx<0)dx=-dx;
                    dy=(s32)(projected_y_high<<16);
                    asm("" : "+l"(dy));
                    dy=dy>>16;
                    asm("" : "+l"(dy));
                    dy=dy-projected_y;
                    asm("" : "+l"(dy));
                    if(dy<0)dy=-dy;
                    if(dx+dy<=15) goto hit_particle;
                }
                {
                    register u32 shifted_index asm("r0")=(u32)index<<16;
                    register u32 increment asm("r6")=0x10000;
                    asm("" : "+l"(shifted_index), "+l"(increment));
                    shifted_index+=increment;
                    scan_particle++;
                    index=shifted_index>>16;
                }
            }while((s16)index<action->capacity);
        }
    }
  pool_done:
    {
        register u8 *flags_low asm("r2")=&action->flags;
        register u8 *flags_high asm("r10");
        register u32 flags_byte asm("r1");
        register u32 flags_mask asm("r0");
        flags_byte=*flags_low;
        asm("" : "+l"(flags_byte));
        flags_mask=flags_byte&16;
        asm("" : "+l"(flags_low), "+l"(flags_mask));
        flags_high=flags_low;
        asm("" : "+h"(flags_high));
        if(flags_mask && (u8)PollTask(task)) {
            action->feedback_x=2;action->feedback_y=2;action->feedback_z=2;action->feedback_mode=6;
            {
                register u8 *clear_base asm("r6");
                PublishCoordinates(task,&action->feedback_x);
                clear_base=flags_high;
                asm("" : "+l"(clear_base));
                *clear_base&=239;
            }
        }
        flags=flags_high;
    }
    switch(action->state) {
    case 0: {
        int height;
        register u32 direction_low asm("r4");
        register s8 *direction_saved asm("r10");
        action->pool=Allocate(2560);Clear(action->pool,2560,CLEAR_CALLBACK);action->capacity=64;
        {
            register u8 *phase_flag asm("r3")=flags;
            register u32 flag_byte asm("r1");
            register u32 flag_mask asm("r0");
            asm("" : "+l"(phase_flag));
            flag_byte=*phase_flag;
            asm("" : "+l"(flag_byte));
            flag_mask=2; flag_mask|=flag_byte;
            asm("" : "+l"(phase_flag), "+l"(flag_mask));
            *phase_flag=flag_mask;
        }
        action->actor->flags&=~1;
        direction_low=62;
        asm("" : "+l"(direction_low));
        direction_low+=(u32)action;
        asm("" : "+l"(direction_low));
        direction_saved=(s8 *)direction_low;
        asm("" : "+h"(direction_saved));
        DirectionStep(*(s8 *)direction_low,&action->dx,&action->dz);
        action->actor->x=((((s16)other->x>>5)-action->dx*4)<<5)+16;
        action->actor->z=((((s16)other->z>>5)-action->dz*4)<<5)+16;
        action->target_x=((((s16)other->x>>5)-action->dx)<<5)+16;
        action->target_z=((((s16)other->z>>5)-action->dz)<<5)+16;
        action->target=(s16)other->height<<8;
        height=((s16)other->height-48)<<8;action->height=height;action->velocity=2304;
        action->actor->height=height>>8;
        Animate(action->actor,7,*direction_saved,action->item);
        action->cooldown=0;action->countdown=0;action->state=1;
        break;
    }
    case 1: {
        struct Vertical *vertical;
        int velocity,limit;
        if(PendingCode(action->actor)==0) {
            s8 first,second;
            register s8 *effect_dz_pointer asm("r8");
            register s8 *post_dz_address asm("r6");
            register struct Actor *post_other asm("r3");
            {
                register u8 *phase_flag asm("r6")=flags;
                register u32 flag_byte asm("r1");
                register u32 flag_mask asm("r0");
                asm("" : "+l"(phase_flag));
                flag_byte=*phase_flag;
                asm("" : "+l"(flag_byte));
                flag_mask=253; flag_mask&=flag_byte;
                asm("" : "+l"(phase_flag), "+l"(flag_mask));
                *phase_flag=flag_mask;
            }
            {
                register struct Actor *animate_actor asm("r0")=other;
                asm("" : "+l"(animate_actor));
                Animate(animate_actor,5,animate_actor->direction,0);
            }
            ChangeFlags(other,0,32768);
            {
                register struct Actor *comparison_actor asm("r2");
                register s32 second_direction asm("r1");
                register s32 first_direction asm("r0")=action->actor->direction;
                asm("" : : "l"(first_direction));
                comparison_actor=other;
                asm("" : "+l"(comparison_actor));
                second_direction=comparison_actor->direction;
                asm("" : : "l"(second_direction));
                CompareDirections(first_direction,second_direction,&first,&second);
            }
            if(first)ChangeFlags(other,0,512);
            if(second)ChangeFlags(other,0,1024);
            action->countdown++;
            {
                register struct Actor *effect_actor asm("r4");
                register s32 shifted_dx asm("r0")=action->dx*16;
                asm("" : "+l"(shifted_dx));
                effect_actor=other;
                asm("" : "+l"(effect_actor));
                action->effect_x=effect_actor->x-shifted_dx;
                action->effect_height=({register s32 shifted_random asm("r0")=RANDOM_MOD(9)+8;asm("" : "+l"(shifted_random));shifted_random;})+effect_actor->height;
                action->effect_z=effect_actor->z-({
                    register s8 *effect_dz_address asm("r3")=&action->dz;
                    register s32 effect_dz asm("r0");
                    /* This same real address later supplies DirectionStep's
                     * OUT and both fresh Z reads after that write. */
                    asm("" : "+l"(effect_dz_address));
                    effect_dz_pointer=effect_dz_address;
                    /* Native R8 captures this initialized address here and
                     * supplies the real later OUT and fresh-read consumers. */
                    asm("" : : "h"(effect_dz_pointer));
                    effect_dz=*effect_dz_address;
                    asm("" : "+l"(effect_dz));
                    effect_dz;
                })*16;
            }
            action->effect_a=1;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,({register u32 event_zero asm("r0")=0;asm("" : "+l"(event_zero));event_zero;}));
            ItemReaction(action->item);
            if(action->countdown<=3) {
                register s32 direction asm("r4")=action->direction;
                register const s8 *table_base asm("r0");
                register const s8 *step_address asm("r1");
                register s32 step_value asm("r0");
                /* Independent original definitions: full signed direction,
                 * ROM base, indexed byte address, then signed step result.
                 * R0 base dies at address formation before R0 result exists. */
                asm("" : : "l"(direction));
                table_base=(const s8*)0x08394579;
                asm("" : : "l"(table_base));
                step_address=table_base+(s16)action->countdown;
                asm("" : "+l"(step_address));
                step_value=*step_address;
                asm("" : : "l"(step_value));
                direction+=step_value;
                if(direction<0)direction+=4;
                if(direction>3)direction-=4;
                {
                    register u8 *read_address asm("r1")=flags;
                    register u32 flag_result asm("r0");
                    register u32 flag_mask asm("r1");
                    register u8 *write_address asm("r2");
                    /* The read address dies before R1 becomes the mask. */
                    asm("" : "+l"(read_address));
                    flag_result=*read_address;
                    asm("" : "+l"(flag_result));
                    flag_mask=16;
                    asm("" : "+l"(flag_mask));
                    flag_result|=flag_mask;
                    asm("" : "+l"(flag_result));
                    write_address=flags;
                    asm("" : "+l"(write_address));
                    *write_address=flag_result;
                }
                /* Native AF728 redefines the saved value as SIGN8 before
                 * DirectionStep; that same R4 value later feeds Animate. */
                direction=(s8)direction;
                asm("" : : "l"(direction));
                DirectionStep((s8)direction,&action->dx,effect_dz_pointer);
                action->actor->x=({
                    /* Native AF738 creates this one low object base; all
                     * four following field reads remain fresh after writes. */
                    post_other=other;
                    asm("" : "+l"(post_other));
                    ((((s16)post_other->x>>5)-action->dx)<<5)+16;
                });
                action->actor->z=((((s16)post_other->z>>5)-({
                    register s32 post_dz asm("r1");
                    /* Native AF756 captures the low address once; its two
                     * actual reads follow DirectionStep's output write. */
                    post_dz_address=effect_dz_pointer;
                    asm("" : "+l"(post_dz_address));
                    post_dz=*post_dz_address;
                    asm("" : "+l"(post_dz));
                    post_dz;
                }))<<5)+16;
                action->target_x=((((s16)post_other->x>>5)-action->dx)<<5)+16;
                action->target_z=((((s16)post_other->z>>5)-(*post_dz_address))<<5)+16;
                Animate(action->actor,7,(s8)direction,action->item);
                if((u32)((s16)action->countdown+1)<=3)ChangeFlags(action->actor,0,8192);
                else ChangeFlags(action->actor,0,8192);
            }
        }
        vertical=(struct Vertical*)&action->velocity;
        asm("" : "+r"(vertical));
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0)vertical->current=limit;
        action->actor->height=action->height>>8;
        MoveActor(action,4);
        if(PollHandles(action->actor)) {
            ClearSecondaryHandles(action->actor);
            Animate(action->actor,7,action->actor->direction,0);ChangeFlags(action->actor,0,4096);
            action->target=(s16)other->height<<8;
            action->height=(s16)other->height<<8;action->velocity=2304;
            action->actor->height=action->height>>8;
            /* Native signed observations precede each NEG; only their
             * stores narrow to LOW8. No hard-register or ABI change. */
            {
                s32 signed_delta=action->dx;
                asm("" : "+r"(signed_delta));
                action->dx=-signed_delta;
            }
            {
                s32 signed_delta=action->dz;
                asm("" : "+r"(signed_delta));
                action->dz=-signed_delta;
            }
            {
                register u8 *phase_flag asm("r3")=flags;
                register u32 raw_flags asm("r1");
                register u32 mask_result asm("r0");
                /* This native site reads and writes one low address. */
                asm("" : "+l"(phase_flag));
                raw_flags=*phase_flag;
                asm("" : "+l"(raw_flags));
                mask_result=253;mask_result&=raw_flags;
                asm("" : "+l"(phase_flag), "+l"(mask_result));
                *phase_flag=mask_result;
            }
            action->state=2;
        }
        break;
    }
    case 2: {
        struct Vertical *vertical;
        int velocity,limit,falling;
        if(action->dx)action->actor->x+=action->dx*2;
        if(action->dz)action->actor->z+=action->dz*2;
        vertical=(struct Vertical*)&action->velocity;
        asm("" : "+r"(vertical));
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        action->actor->height=action->height>>8;
        if(falling==0) {
            Animate(action->actor,3,action->actor->direction,0);action->countdown=falling;
            action->effect_x=action->actor->x;action->effect_height=action->actor->height+40;action->effect_z=action->actor->z;
            action->effect_a=7;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,falling);
            Cue(203);action->state=3;
        }
        break;
    }
    case 3: {
        register u32 prior asm("r1")=action->countdown;
        s16 timer;
        register s32 incremented asm("r0");
        asm("" : "+l"(prior));
        incremented=prior+1;
        asm("" : "+l"(incremented));
        action->countdown=incremented;timer=(s16)incremented;
        if(timer<=31) {
            if(timer>15) {
                s16 x,y;
                register s32 scale_x asm("r4");
                register s32 scale_y asm("r0");
                register void *draw_resource asm("r5");
                Project(action->actor->x,action->actor->height+64,action->actor->z,&x,&y);
                scale_x=RANDOM_MOD(257);
                asm("" : "+l"(scale_x));
                scale_x=(s16)(scale_x+128);
                asm("" : "+l"(scale_x));
                scale_y=(s16)(RANDOM_MOD(257)+128);
                asm("" : "+l"(scale_y));
                /* Native AF9B0 defines the real resource in R5 after the
                 * second remainder, before OUT reads and outgoing stores.
                 * Its final R0 use precedes the shared MOV R3; BL tail. */
                draw_resource=(void*)0x08394560;
                asm("" : "+l"(draw_resource));
                Draw(draw_resource,x,y,0,0,0,0,2,0,scale_x,scale_y,0,1);
            }
        } else if(timer==32)Animate(action->actor,4,action->actor->direction,0);
        else {
            s16 step=(s16)(prior-31);
            s16 x,y;
            register s32 scale_x asm("r4");
            s32 scale_y;
            int rise;
            const s8 *project_dx_source;
            const s8 *project_dz_source;
            if(step>32) {
                register s32 spawn_distance asm("r9");
                u32 ordinal;
                step=32;action->countdown=0;action->state=4;
                Project(other->x,other->height+24,other->z,&x,&y);
                /* Native initial ordinal is defined after Project, distinct
                 * from the earlier countdown zero; no value crosses that call. */
                ordinal=0;
                asm("" : "+r"(ordinal));
                /* Native other/R9's last use was the Project above. The
                 * new R9 quantity is the real nonfolded working distance,
                 * consumed by four high-input MULs and two height deltas. */
                spawn_distance=32;
                asm("" : "+h"(spawn_distance));
                do {
                    struct Particle *particle;
                    register struct Particle *pool_input asm("r12");
                    register u32 capacity_input asm("r8");
                    int world_y;
                    register s32 world_x asm("r4");
                    register s32 world_z asm("r0");
                    register s32 z_direction asm("r0");
                    register s32 z_product asm("r6");
                    s32 component_delta,actor_component;
                    register u32 shifted_ordinal asm("r5");
                    /* AFA6A..70 observes both helper inputs before world
                     * components; every loop iteration observes them afresh. */
                    pool_input=action->pool;
                    /* Native R12 holds only this real pre-call pool input;
                     * its final read is the R0 argument handoff before BL. */
                    asm("" : "+h"(pool_input));
                    capacity_input=action->capacity;
                    asm("" : "+h"(capacity_input));
                    component_delta=action->dz*spawn_distance;
                    actor_component=(s16)action->actor->x;
                    /* Real shifted ordinal survives Admit/Advance/Emit and
                     * supplies both zero choices and the next ordinal. */
                    shifted_ordinal=ordinal<<16;
                    asm("" : "+l"(shifted_ordinal));
                    if(shifted_ordinal!=0)world_x=actor_component-component_delta;
                    else world_x=actor_component+component_delta;
                    {
                        register s32 height_snapshot asm("r1")=(s16)action->actor->height;
                        register s32 height_delta asm("r0");
                        /* Actual signed height is read before this delta. */
                        asm("" : "+l"(height_snapshot));
                        height_delta=spawn_distance;
                        asm("" : "+l"(height_delta));
                        height_delta-=32;
                        asm("" : "+l"(height_delta));
                        world_y=height_snapshot-height_delta;
                    }
                    /* The signed direction dies at the destructive product;
                     * that product dies at the distinct real R0 offset copy. */
                    z_direction=action->dx;
                    asm("" : "+l"(z_direction));
                    z_product=spawn_distance;
                    asm("" : "+l"(z_product));
                    z_product*=z_direction;
                    asm("" : "+l"(z_product));
                    world_z=z_product;
                    asm("" : "+l"(world_z));
                    actor_component=(s16)action->actor->z;
                    if(shifted_ordinal!=0)world_z=actor_component-world_z;
                    else world_z=actor_component+world_z;
                    /* Native conditional results feed the real R2/stack
                     * arguments from R4/R0. Keep their actual definitions in
                     * the arms instead of first-jump speculative factoring. */
                    asm("" : : "l"(world_x), "l"(world_z));
                    particle=AdmitParticle(pool_input,capacity_input,world_x,world_y,world_z);
                    particle->flags=0;particle->scale_x=128;particle->scale_y=384;particle->threshold=2048;
                    particle->target_x=particle->x;particle->target_y=particle->y-32768;
                    AdvanceStep(particle);particle->remaining=1;
                    particle->target_x=x<<8;particle->target_y=y<<8;
                    {
                        s32 effect_delta=action->dz*spawn_distance;
                        register s32 effect_component asm("r0")=(s16)action->actor->x;
                        /* Native AFB14..26 reads these inputs once after
                         * AdvanceStep, before the ordinal chooses ADD/SUB.
                         * The initialized fullword R0 result is consumed by
                         * the real LOW16 store; no value crosses the callback. */
                        if(shifted_ordinal!=0)effect_component-=effect_delta;
                        else effect_component+=effect_delta;
                        asm("" : : "l"(effect_component));
                        action->effect_x=effect_component;
                    }
                    {
                        register struct Actor *height_actor asm("r0")=action->actor;
                        register s32 height_delta asm("r1");
                        /* This site observes the actor before the delta,
                         * then loads unsigned H10 for the LOW16 store. */
                        asm("" : "+l"(height_actor));
                        height_delta=spawn_distance;
                        asm("" : "+l"(height_delta));
                        height_delta-=32;
                        asm("" : "+l"(height_delta));
                        action->effect_height=height_actor->height-height_delta;
                    }
                    {
                        s32 effect_delta=action->dx*spawn_distance;
                        register s32 effect_component asm("r0")=(s16)action->actor->z;
                        if(shifted_ordinal!=0)effect_component-=effect_delta;
                        else effect_component+=effect_delta;
                        asm("" : : "l"(effect_component));
                        action->effect_z=effect_component;
                    }
                    action->effect_a=4;action->effect_b=0;
                    Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,action->effect_b);
                    ordinal=(shifted_ordinal+0x10000)>>16;
                }while((s16)ordinal<=1);
                action->hit_sound=282;Cue(123);
                {
                    register u8 *read_address asm("r0")=flags;
                    register u32 raw_flags asm("r1");
                    register u32 flag_result asm("r0");
                    register u8 *write_address asm("r1");
                    asm("" : "+l"(read_address));
                    raw_flags=*read_address;
                    flag_result=16;
                    /* Both real OR inputs are initialized here. No memory
                     * read or consumer separates their observations. */
                    asm("" : "+l"(raw_flags), "+l"(flag_result));
                    flag_result|=raw_flags;
                    /* Raw R1 dies at OR before the real store address R1.
                     * Observe both initialized store inputs at this point. */
                    write_address=flags;
                    asm("" : "+l"(flag_result), "+l"(write_address));
                    *write_address=flag_result;
                }
            }
            Project(({
                struct Actor *project_x_actor=action->actor;
                register const s8 *project_dz_address asm("r2")=&action->dz;
                register s32 project_dz asm("r0");
                asm("" : "+l"(project_dz_address));
                project_dz_source=project_dz_address;
                project_dz=*project_dz_address;
                asm("" : "+l"(project_dz));
                project_x_actor->x+project_dz*step;
            }),({
                rise=step-32;
                action->actor->height-rise;
            }),({
                register const s8 *project_dx_address asm("r4")=&action->dx;
                register s32 project_dx asm("r2");
                /* The real address survives the signed byte read as a
                 * different quantity from its destructive R2 result. */
                asm("" : "+l"(project_dx_address));
                project_dx_source=project_dx_address;
                project_dx=*project_dx_address;
                asm("" : "+l"(project_dx));
                action->actor->z+project_dx*step;
            }),&x,&y);
            /* Each native final-draw producer is SIGN16-normalized as a full
             * working value before the next Random or stack-argument setup. */
            scale_x=RANDOM_MOD(257);
            /* Actual first remainder is captured before ADD128; its initialized
             * R4 interval survives the second Random and the real Draw input. */
            asm("" : "+l"(scale_x));
            scale_x=(s16)(scale_x+128);
            asm("" : "+l"(scale_x));
            scale_y=(s16)(RANDOM_MOD(257)+128);
            asm("" : "+r"(scale_y));
            Draw((void*)0x08394560,x,y,0,0,0,0,2,0,scale_x,scale_y,0,1);
            Project(action->actor->x-(*project_dz_source)*step,action->actor->height-rise,action->actor->z-(*project_dx_source)*step,&x,&y);
            /* Each native final-draw producer is SIGN16-normalized as a full
             * working value before the next Random or stack-argument setup. */
            scale_x=RANDOM_MOD(257);
            /* Actual first remainder is captured before ADD128; its initialized
             * R4 interval survives the second Random and the real Draw input. */
            asm("" : "+l"(scale_x));
            scale_x=(s16)(scale_x+128);
            asm("" : "+l"(scale_x));
            scale_y=(s16)(RANDOM_MOD(257)+128);
            asm("" : "+r"(scale_y));
            Draw((void*)0x08394560,x,y,0,0,0,0,2,0,scale_x,scale_y,0,1);
        }
        break;
    }
    case 4:
        if((s16)action->countdown<=7)action->countdown++;
        else {
            s16 x,y;
            u32 index;
            struct Particle *particle;
            Project(other->x,other->height,other->z,&x,&y);y-=8;
            particle=action->pool;
            /* The retarget index is first defined after Project and pool load.
             * Its entry compare uses that real fullword zero; only the native
             * increment/backedge normalizes and sign-tests the LOW16 value. */
            index=0;
            asm("" : "+r"(index));
            if((s32)index<action->capacity)do {
                if(particle->sprite) {
                    particle->target_x=x<<8;particle->target_y=y<<8;
                    particle->threshold=((s16)RANDOM_MOD(5)<<8)+1536;
                    particle->remaining=100;
                }
                {
                    register u32 prior_index asm("r2")=index;
                    register u32 shifted_index asm("r0");
                    register u32 increment asm("r3");
                    asm("" : "+l"(prior_index));
                    shifted_index=prior_index<<16;
                    increment=0x10000;
                    asm("" : "+l"(shifted_index), "+l"(increment));
                    shifted_index+=increment;
                    particle++;
                    index=shifted_index>>16;
                }
            }while((s16)index<action->capacity);
            Cue(123);
            {
                register u8 *phase_flag asm("r3")=flags;
                register u32 raw_flags asm("r1");
                register u32 mask_result asm("r0");
                /* This native site reads and writes one low address. */
                asm("" : "+l"(phase_flag));
                raw_flags=*phase_flag;
                asm("" : "+l"(raw_flags));
                mask_result=16;mask_result|=raw_flags;
                asm("" : "+l"(phase_flag), "+l"(mask_result));
                *phase_flag=mask_result;
            }
            action->state=5;
        }
        break;
    case 5:
        if(pending==0) {
            u16 *clear;
            Free(action->pool);action->pool=0;
            action->target=((s16)other->height-48)<<8;
            action->height=(s16)other->height<<8;action->velocity=pending;
            action->actor->height=action->height>>8;
            clear=&action->cleared[2];
            /* Original AFDEE tests these 32-bit cursor addresses with BGE. */
            do{*clear=0;clear--;}while((s32)clear>=(s32)&action->cleared[0]);
            {
                register u8 *phase_flag asm("r3")=flags;
                register u32 flag_byte asm("r1");
                register u32 flag_mask asm("r0");
                /* Same real pointer reads and writes the byte after the
                 * clear loop; native AFDF0..F8 has no second SL capture. */
                asm("" : "+l"(phase_flag));
                flag_byte=*phase_flag;
                asm("" : "+l"(flag_byte));
                flag_mask=2;flag_mask|=flag_byte;
                asm("" : "+l"(phase_flag), "+l"(flag_mask));
                *phase_flag=flag_mask;
            }
            Animate(action->actor,3,action->actor->direction,0);action->state=6;
        }
        break;
    case 6: {
        struct Vertical *vertical;
        int velocity,limit,falling;
        if(action->dx)action->actor->x+=action->dx*4;
        if(action->dz)action->actor->z+=action->dz*4;
        vertical=(struct Vertical*)&action->velocity;
        asm("" : "+r"(vertical));
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        action->actor->height=action->height>>8;
        if(falling==0) {
            register u8 *phase_flag asm("r3");
            register u32 flag_byte asm("r0");
            register u32 updated_flags asm("r1");
            action->actor->flags|=1;
            /* Native AFE84..90 has one read/store address, a raw byte that
             * dies at AND, and the initialized mask/result reused by the
             * following predicate. All three are real operation consumers. */
            phase_flag=flags;
            asm("" : "+l"(phase_flag));
            flag_byte=*phase_flag;
            asm("" : "+l"(flag_byte));
            updated_flags=253;
            updated_flags&=flag_byte;
            asm("" : "+l"(phase_flag), "+l"(updated_flags));
            *phase_flag=updated_flags;
            if((updated_flags&12)==0) {
                register struct Actor *cell_actor asm("r4")=other;
                asm("" : "+l"(cell_actor));
                action->target=CellPolicy(other,(s32)(cell_actor->x<<19)>>24,(s32)(cell_actor->z<<19)>>24)<<12;
                action->height=(s16)cell_actor->height<<8;action->velocity=-1024;action->state=7;
            }
        }
        break;
    }
    case 7: {
        struct Vertical *vertical=(struct Vertical*)&action->velocity;
        int velocity,limit,falling;
        asm("" : "+r"(vertical));
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        other->height=action->height>>8;
        if(falling==0) {
            Cue(137);
            {
                register struct Actor *direction_actor asm("r3")=other;
                s32 effect_direction;
                asm("" : : "l"(direction_actor));
                effect_direction=direction_actor->direction;
                Animate(other,5,effect_direction,0);
            }
            {
                register struct Actor *effect_actor asm("r4")=other;
                asm("" : "+l"(effect_actor));
                action->effect_x=effect_actor->x;
                action->effect_height=effect_actor->height;
                action->effect_z=effect_actor->z;
            }
            action->effect_a=2;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,falling);
            *flags=0;return 0;
        }
        break;
    }
    }
    return 1;
}
asm(".global AdvanceStep\n.thumb_set AdvanceStep,0x08007ad1\n");
asm(".global Random\n.thumb_set Random,0x08002805\n");
asm(".global SignedRemainder\n.thumb_set SignedRemainder,0x08142951\n");
asm(".global Draw\n.thumb_set Draw,0x080018a1\n");
asm(".global Project\n.thumb_set Project,0x0801c985\n");
asm(".global Emit\n.thumb_set Emit,0x080e2c01\n");
asm(".global Cue\n.thumb_set Cue,0x08141521\n");
asm(".global Animate\n.thumb_set Animate,0x0809836d\n");
asm(".global ChangeFlags\n.thumb_set ChangeFlags,0x0809a571\n");
asm(".global PollTask\n.thumb_set PollTask,0x080d3879\n");
asm(".global PublishCoordinates\n.thumb_set PublishCoordinates,0x080e2849\n");
asm(".global DirectionStep\n.thumb_set DirectionStep,0x0809d66d\n");
asm(".global Allocate\n.thumb_set Allocate,0x08022841\n");
asm(".global Free\n.thumb_set Free,0x08022855\n");
asm(".global Clear\n.thumb_set Clear,0x0814224d\n");
asm(".global MoveActor\n.thumb_set MoveActor,0x080a9e6d\n");
asm(".global PendingCode\n.thumb_set PendingCode,0x08099c35\n");
asm(".global PollHandles\n.thumb_set PollHandles,0x08099c65\n");
asm(".global AdmitParticle\n.thumb_set AdmitParticle,0x080a96b1\n");
asm(".global AdmitDirectedParticle\n.thumb_set AdmitDirectedParticle,0x080a97ed\n");
asm(".global CellPolicy\n.thumb_set CellPolicy,0x08099c1d\n");
asm(".global CompareDirections\n.thumb_set CompareDirections,0x080a8391\n");
asm(".global ItemReaction\n.thumb_set ItemReaction,0x080a7ec5\n");
asm(".global ClearSecondaryHandles\n.thumb_set ClearSecondaryHandles,0x0809a09d\n");
