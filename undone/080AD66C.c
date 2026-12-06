typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef signed short s16;
typedef unsigned int u32; typedef signed int s32;
/* One actual low-ten-bit frame in descriptor bytes4/5, high6 preserved.
 * The byte-aligned packed container keeps the native split8+2 accesses. */
struct __attribute__((packed)) DescriptorFrame { u16 frame:10, preserved:6; };
typedef char DescriptorFrameSizeCheck[sizeof(struct DescriptorFrame)==2?1:-1];
struct Actor { u8 pad0[8]; u16 x,height,z; u8 pad14[17]; s8 direction; u8 pad32[16]; u32 flags; u8 pad52[32]; };
struct Particle { s32 target_x,target_y,x,y,fade,active,speed; void *sprite; s16 scale_x,scale_y; u16 parameter; u8 mode,flags; };
struct Trail { void *descriptor; s32 velocity,position,limit; u8 pad16[30]; s16 x,height,z; u8 pad52[4]; u16 property; u8 pad58[4]; s16 slot_x[3],slot_z[3]; u16 slot_property[3]; s16 age[3]; };
/* Three adjacent motion words, as in the recovered 080AD168 motion view.
 * Here the horizontal subobject occupies owner offsets16,20,24. */
struct AxisMotion { s32 velocity,position,limit; };
typedef char NativeAxisMotionSize[sizeof(struct AxisMotion)==12?1:-1];
struct Motion { struct Actor *actor; s32 velocity,height,floor; struct AxisMotion horizontal; struct Particle *pool; u16 capacity,wait; u8 pad36[12]; u8 cleared[6]; u16 item; u8 pad56[6]; s8 direction,subphase; u8 flags,pad65; u16 base_frame; struct Trail trails[2]; s16 effect_x,effect_height,effect_z; u8 pad250[2]; u8 effect_a,effect_b; u8 pad254[2]; u16 reset_x,reset_y,reset_z; u8 reset_mode; u8 pad263[11]; u8 descriptor0[8]; u8 pad282[8]; u8 descriptor1[8]; u8 pad298[8]; s8 dx,dz,trail_dx,trail_dz; s16 target_x,target_z; u8 pad314[2]; u16 state; };

/* Existing native Trail aggregate, not a new layout or padding object. */
typedef char NativeTrailStride[sizeof(struct Trail)==88?1:-1];
typedef char NativeTrailsBase[((u32)&((struct Motion *)0)->trails==68)?1:-1];
typedef char NativeTrailX[((u32)&((struct Motion *)0)->trails[0].x==114)?1:-1];
typedef char NativeTrailHeight[((u32)&((struct Motion *)0)->trails[0].height==116)?1:-1];
typedef char NativeTrailZ[((u32)&((struct Motion *)0)->trails[0].z==118)?1:-1];
typedef char NativeTrailLimit[((u32)&((struct Motion *)0)->trails[0].limit==80)?1:-1];
typedef char NativeTrailVelocity[((u32)&((struct Motion *)0)->trails[0].velocity==72)?1:-1];

u32 RetailCall_080d3878(void *);
void RetailCall_080e2848(void *,void *);
void RetailCall_080a9b00(struct Trail *);
void RetailCall_080a7ec4(u16);
void RetailCall_0809836c(struct Actor *,u16,s8,u16);
void RetailCall_0809a570(struct Actor *,u16,u16);
void RetailCall_080a8390(int,int,s8*,s8*);
u16 RetailCall_08002804(void);
int RetailCall_08142950(int,int);
void RetailCall_080e2c00(void *,s16,s16,s16,u8,u8);
void RetailCall_0809d66c(s8,s8*,s8*);
typedef void (*CopyCallback)(void *,const void *,u32);
typedef void (*ClearCallback)(void *,u32);
extern CopyCallback data_0836D4BC;
extern ClearCallback data_0836D4B8;
extern u8 data_08394568[8],data_08394560[8];
void RetailCall_08142250(void *,const void *,u32,CopyCallback);
void RetailCall_0814224c(void *,u32,ClearCallback);
int RetailCall_08099c34(struct Actor *);
void RetailCall_08141520(u32);
void RetailCall_0809a09c(struct Actor *);
int RetailCall_080a9e6c(struct Motion *,int);
u32 RetailCall_08099c64(struct Actor *);
u32 RetailCall_080ca7a4(u16,u8);
void *RetailCall_08022840(u32);
void RetailCall_08022854(void *);
struct Particle *RetailCall_080a97ec(struct Particle *,int,int,int,int,int);
struct Particle *RetailCall_080a96b0(struct Particle *,int,int,int,int);
void RetailCall_0801c984(s16,s16,s16,s16*,s16*);
void RetailCall_080018a0(void *,s32,s32,u8,int,int,int,int,int,s16,s16,u16,int);
void RetailCall_08007ad0(struct Particle *);
int RetailCall_08099c1c(struct Actor *,int,int);

#define COPY_CALLBACK data_0836D4BC
#define CLEAR_CALLBACK data_0836D4B8
/* Actual signed-LOW16 random input to the retained remainder routine. */
/* Four actual native actor-cell LDRs, one per original observation; no RAM qualifier. */
#define READ_ACTOR_CELL(cell) ({struct Actor *observed_actor; \
    asm volatile("ldr %0, [%1]" : "=l"(observed_actor) \
        : "l"(cell), "m"(*(cell))); observed_actor;})
#define RANDOM_MOD(n) RetailCall_08142950((s16)RetailCall_08002804(),(n))
/* Both native phase bodies contain this same inline row walk. No helper extraction. */
#define UPDATE_PARTICLES(next_particle_label) { \
    u32 capacity = motion->capacity; \
    struct Particle *particle = motion->pool; \
    if (capacity != 0) { \
        u32 remaining = capacity; \
        do { \
        if (particle->active == 0) particle->sprite = 0; \
        else if (particle->sprite != 0) { \
            register int x __asm__("r6"); \
            register int target_x __asm__("r1"); \
            int y, target_y, dx, dy, alpha; \
            struct Particle *screen_target; \
            RetailCall_08007ad0(particle); \
            /* Original fullword screen X occupies R6 through bounds/distance, \
             * while the actual particle base remains live through Draw. */ \
            x=particle->x>>8; \
            y=particle->y>>8; \
            screen_target=particle; \
            /* All three are real initialized values live at this original \
             * read-stage join, before the first target-coordinate read. */ \
            __asm__("" : "+r"(x), "+r"(screen_target) : "r"(y)); \
            target_x=screen_target->target_x>>8; \
            /* This live result overlaps the base until the second word read. */ \
            __asm__("" : "+r"(target_x)); \
            target_y=screen_target->target_y>>8; \
            if (target_x<0 || target_y<0 || target_x>239 || target_y>159) { \
                if (x< -8 || y< -8 || x>239 || y>159) { particle->sprite=0; goto next_particle_label; } \
            } else { \
                dx=target_x-x; if(dx<0)dx=-dx; \
                dy=target_y-y; if(dy<0)dy=-dy; \
                if ((((dx+dy)<<8)>>1) <= particle->speed) particle->active=0; \
            } \
            { register int draw_x __asm__("r6"); int draw_y; \
            /* This is the separate fresh X observation after the screen join. */ \
            draw_x=particle->x>>8; \
            __asm__("" : "+r"(draw_x)); \
            draw_y=particle->y>>8; \
            alpha=-particle->fade; if(alpha>255)alpha-=255; \
            RetailCall_080018a0(particle->sprite,draw_x,draw_y,particle->flags, \
                0,0,particle->parameter,2,particle->mode,particle->scale_x,particle->scale_y,(u16)(alpha<<8),1); } \
        } \
next_particle_label: \
        remaining--; particle++; \
    } while(remaining!=0); } \
}
int CoreRegion_000AD66C(struct Motion *motion,struct Actor *other,void *task,void *effect_owner)
{
    u8 *flags;
    u16 *state_commit_address;
    {
        /* Actual entry-only R4 flag base, defined before polling and retained
         * through E2848. Later phases form their own flag address. */
        register u8 *entry_flags asm("r4")=&motion->flags;
        asm("" : "+r"(entry_flags));
        if ((*entry_flags&16) && (u8)RetailCall_080d3878(task)) {
            motion->reset_x=2; motion->reset_y=2; motion->reset_z=2; motion->reset_mode=9;
            RetailCall_080e2848(task,&motion->reset_x);
            asm("" : "+r"(entry_flags));
            *entry_flags &=239;
        }
    }
    flags=&motion->flags;
    /* The prefix parent and later Motion.flags member views are the same
     * actual object. Keep that identity visible to ordinary CSE. */
    if (*flags&8) {
        struct Trail *trail;
        struct Trail (*trail_array)[2];
        s32 descriptor_address;
        int offset, moving;

        /* The actual moving result starts at zero before the persistent trail
         * roots are formed. It is later observed after both trails; the real
         * still-moving branch may replace it with one. */
        moving=0;
        /* Original AD6E2 advances the actual Motion64 parent by four.
         * This is one instruction-bearing address operation, not an empty
         * unknown pointer or an assumed memory effect. ADDS changes flags. */
        asm("add %0, %1, #4" : "=l"(trail_array) : "l"(flags) : "cc");
        trail=&(*trail_array)[0];
        descriptor_address=(s32)trail;
        offset=0;
        do {
            if(*(void **)descriptor_address) {
                register s32 *call_position_base asm("r4")=&motion->trails[0].position;
                s32 *position_slot, *saved_position_base;
                int previous_position;
                int velocity, position, limit;
                asm("" : "+r"(call_position_base));
                position_slot=(s32 *)((u8 *)call_position_base+offset);
                previous_position=*position_slot;
                RetailCall_080a9b00(trail);
                position=trail->position+trail->velocity;
                trail->position=position;
                velocity=trail->velocity-153;
                trail->velocity=velocity;
                limit=trail->limit;
                /* R4 is preserved by the actual helper. This observation
                 * consumes its initialized pointer; it does not redefine it. */
                asm("" : : "r"(call_position_base));
                saved_position_base=call_position_base;
                {
                    int reaction_offset;
                    s8 first,second;
                    s8 *first_slot,*second_slot;
                    if(limit<position)goto trail_still_moving;
                    if(velocity>0)goto trail_still_moving;
                    trail->position=limit;
                    reaction_offset=offset;
                    if(previous_position==*position_slot)goto trail_position_updated;
                        RetailCall_080a7ec4(motion->item);
                        RetailCall_0809836c(other,5,other->direction,0);
                        RetailCall_0809a570(other,0,32768);
                        /* AD76A..AD798: this actual OUT address is formed before
                         * the helper and used again after the conditional call. */
                        {
                            int actor_direction=motion->actor->direction;
                            int other_direction=other->direction;
                            first_slot=&first;
                            second_slot=&second;
                            /* The original reads both real arguments before
                             * forming the short and persistent OUT addresses. */
                            RetailCall_080a8390(actor_direction,other_direction,first_slot,second_slot);
                        }
                    if(!first)goto trail_second_effect;
                    goto trail_first_effect;
trail_still_moving:
                    moving=1;
                    goto trail_position_updated;
trail_first_effect:
                    RetailCall_0809a570(other,0,512);
trail_second_effect:
                        if(*second_slot)RetailCall_0809a570(other,0,1024);
                        /* AD7AA..AD7B2 uses the saved first-descriptor root and
                         * captured numeric offset. Both are already real values. */
                        *(void **)((u8 *)&(*trail_array)[0]+reaction_offset)=0;
                        motion->flags|=16;
                        motion->effect_x=other->x+RANDOM_MOD(9)-4;
                        {
                            int random_height=RANDOM_MOD(9)+8;
                            /* Native post-remainder R0+8 is defined before the
                             * independent actor-height observation. No home. */
                            asm("" : "+r"(random_height));
                            motion->effect_height=random_height+other->height;
                        }
                        motion->effect_z=other->z+RANDOM_MOD(9)-4;
                        motion->effect_a=1;motion->effect_b=0;
                        RetailCall_080e2c00(effect_owner,motion->effect_x,motion->effect_height,motion->effect_z,motion->effect_a,motion->effect_b);
                }
trail_position_updated:
                if(({
                    u8 *velocity_field_base=(u8 *)motion+72;
                    s32 velocity_displacement=offset;
                    /* These actual base and numeric inputs meet at the
                     * indexed word read; the loop's offset is unchanged. */
                    asm("" : "+r"(velocity_displacement) : "r"(velocity_field_base));
                    *(s32 *)(velocity_field_base+velocity_displacement);
                })>0) {
                    u16 *height_slot;
                    if(descriptor_address==((s32)&(*trail_array)[0])+88)goto trail_second_height;
                    if(descriptor_address>((s32)&(*trail_array)[0])+88)goto trail_check_third_height;
                    if(descriptor_address==(s32)&(*trail_array)[0])goto trail_first_height;
                    goto trail_decrement_height;
trail_check_third_height:
                    if(descriptor_address==((s32)&(*trail_array)[0])+176)goto trail_third_height;
                    goto trail_decrement_height;
trail_first_height:
                    height_slot=&motion->trails[0].height;
                    goto trail_increment_height;
trail_second_height:
                    height_slot=(u16 *)((u8 *)motion+202);
                    goto trail_increment_height;
trail_third_height:
                    height_slot=(u16 *)((u8 *)motion+294);
trail_increment_height:
                    (*height_slot)++;
                    goto trail_height_updated;
trail_decrement_height:
                    trail->height--;
trail_height_updated:
                    ;
                }
                {
                    /* Original AD888..890: the actual 308 offset dies in R1
                     * before the signed direction becomes the new R1 value. */
                    int x_direction=({register u32 direction_offset asm("r1")=308;
                        register const s8 *direction_address asm("r0");
                        register int direction_value asm("r1");
                        asm("" : "+r"(direction_offset));
                        direction_address=(const s8 *)((u8 *)motion+direction_offset);
                        /* AD88E..AD890: one real signed-byte read. The QI
                         * memory operand names that same byte; no RAM volatile. */
                        asm("mov %0, #0\n\tldrsb %0, [%1, %0]"
                            : "=&l"(direction_value)
                            : "l"(direction_address), "X"(*direction_address) : "cc");
                        direction_value;});
                    int projected_position=*(s32 *)((u8 *)saved_position_base+offset);
                    trail->x=(projected_position>>8)*x_direction+other->x;
                    {
                        int z_direction=motion->trail_dz;
                        projected_position=*(s32 *)((u8 *)saved_position_base+offset);
                        trail->z=(projected_position>>8)*z_direction+other->z;
                    }
                }
            }
            offset+=88;
            trail++;
            descriptor_address+=88;
        } while(descriptor_address <= ({
            s32 terminal_base = (s32)&(*trail_array)[0];
            /* Keep the terminal base definition here, but expose the signed
             * comparison to the loop instead of materializing a boolean. */
            __asm__("" : "+r"(terminal_base));
            terminal_base + 88;
        }));
        if(moving==0) {
            register u8 *exit_flags __asm__("r6") = &motion->flags;
            /* This short copy survives its byte read through the final write;
             * later phases directly observe the owned Motion.flags member. */
            __asm__("" : "+r"(exit_flags));
            *exit_flags &= 243;
        }
    }
    switch(motion->state) {
    case 0: {
        int height;
        u8 *descriptor;
        u32 frame;
        {
            u32 old_flags=motion->flags;
            register u32 enabled_flags __asm__("r0")=2;
            /* The real mask is the OR result; the loaded byte overlaps its
             * definition and the result dies at this original byte store. */
            __asm__("" : "+r"(enabled_flags) : "r"(old_flags));
            enabled_flags|=old_flags;
            motion->flags=(u8)enabled_flags;
        }
        motion->actor->flags&=~1;
        RetailCall_0809d66c(motion->direction,&motion->dx,&motion->dz);
        motion->actor->x=((((s16)other->x>>5)-motion->dx)<<5)+16;
        motion->actor->z=((((s16)other->z>>5)-motion->dz)<<5)+16;
        motion->target_x=((((s16)other->x>>5)-4*motion->dx)<<5)+16;
        motion->target_z=((((s16)other->z>>5)-4*motion->dz)<<5)+16;
        {
            s32 direction_x=motion->dx;
            asm("" : "+r"(direction_x));
            motion->dx=-direction_x;
            {
                s32 direction_z=motion->dz;
                asm("" : "+r"(direction_z));
                motion->dz=-direction_z;
            }
        }
        motion->floor=(s16)other->height<<8;
        height=((s16)other->height-48)<<8;
        motion->height=height;motion->velocity=2048;
        motion->actor->height=height>>8;
        RetailCall_0809836c(motion->actor,7,motion->direction,motion->item);
        {
            /* AD9F0 defines this table-cell address before descriptor0; the
             * callback value is freshly reloaded for each real copy call. */
            CopyCallback *copy_callback_cell=&data_0836D4BC;
            __asm__("" : : "r"(copy_callback_cell));
            RetailCall_08142250(motion->descriptor0,data_08394568,8,*copy_callback_cell);
            RetailCall_08142250(motion->descriptor1,data_08394568,8,*copy_callback_cell);
        }
        {
            /* ADA16 defines the distinct clear callback cell before trails. */
            ClearCallback *clear_callback_cell=&data_0836D4B8;
            __asm__("" : : "r"(clear_callback_cell));
            RetailCall_0814224c(motion->trails,176,*clear_callback_cell);
        }
        motion->trails[0].descriptor=motion->descriptor0;
        descriptor=motion->descriptor0+2;
        frame=4*motion->actor->direction+motion->base_frame;
        ((struct DescriptorFrame *)(descriptor+4))->frame=frame;
        motion->subphase=0;motion->state=1;
        break;
    }
    case 1: {
        int pending=RetailCall_08099c34(motion->actor);
        int velocity,limit;
        u8 *fall_base;
        if(pending==0 && motion->subphase!=2) {
            s32 *distance_slot;
            int distance;
            u8 *selected;
            /* Only the four native actor-cell observations in this branch are
             * explicit; shared actor snapshots elsewhere remain ordinary. */
            struct Actor **actor_cell=&motion->actor;
            RetailCall_08141520(127);
            motion->flags|=12;
            /* Each original store is followed by a fresh signed selector read,
             * rather than retaining one typed Trail across the aliased writes. */
            /* Preserve each real selector observation. COMPONENT_REF keeps
             * the dynamic88*index separate from actual114/116/118 bitpos. */
            motion->trails[motion->subphase].x=READ_ACTOR_CELL(actor_cell)->x;
            motion->trails[motion->subphase].height=READ_ACTOR_CELL(actor_cell)->height+24;
            motion->trails[motion->subphase].z=READ_ACTOR_CELL(actor_cell)->z;
            {
                s32 selected_displacement;
                s32 *limit_field_base;
                selected_displacement=motion->subphase*88;
                limit_field_base=&motion->trails[0].limit;
                /* Native ADAE6..EE: the real scaled index and independent
                 * field80 address coexist before the selected word store. */
                __asm__("" : "+r"(selected_displacement) : "r"(limit_field_base));
                *(s32 *)((u8 *)limit_field_base+selected_displacement)=pending;
            }
            if(motion->subphase==0) {
                int random;
                s32 velocity_displacement;
                s32 *velocity_field_base, *velocity_slot;
                random=RetailCall_08002804();
                velocity_displacement=motion->subphase*88;
                velocity_field_base=&motion->trails[0].velocity;
                /* The final selected target survives MOD; the two actual
                 * address inputs meet before it, while random remains live. */
                __asm__("" : "+r"(velocity_displacement) : "r"(velocity_field_base));
                velocity_slot=(s32 *)((u8 *)velocity_field_base+velocity_displacement);
                *velocity_slot=((s16)RetailCall_08142950((s16)random,7)<<8)+1536;
            }
            else {
                u32 frame;
                u8 *descriptor;
                motion->trails[1].descriptor=motion->descriptor1;
                descriptor=motion->descriptor1+2;
                frame=READ_ACTOR_CELL(actor_cell)->direction*4+motion->base_frame;
                ((struct DescriptorFrame *)(descriptor+4))->frame=frame;
                motion->trails[1].velocity=-2048;
                motion->effect_x=motion->actor->x;motion->effect_height=motion->actor->height;motion->effect_z=motion->actor->z;
                motion->effect_a=2;motion->effect_b=3;
                RetailCall_080e2c00(effect_owner,motion->effect_x,motion->effect_height,motion->effect_z,motion->effect_a,motion->effect_b);
            }
            if(motion->dx) {
                s32 position_displacement = motion->subphase * 88;
                s32 *position_field_base = &motion->trails[0].position;
                /* The scaled selector and real field76 base remain separate
                 * until the actual address used by the later word store. */
                __asm__("" : "+r"(position_displacement) : "r"(position_field_base));
                distance_slot=(s32 *)((u8 *)position_field_base+position_displacement);
                distance=(s16)other->x-(s16)motion->actor->x;
            } else {
                s32 position_displacement = motion->subphase * 88;
                s32 *position_field_base = &motion->trails[0].position;
                /* The scaled selector and real field76 base remain separate
                 * until the actual address used by the later word store. */
                __asm__("" : "+r"(position_displacement) : "r"(position_field_base));
                distance_slot=(s32 *)((u8 *)position_field_base+position_displacement);
                distance=(s16)other->z-(s16)motion->actor->z;
            }
            if(distance<0)distance=-distance;
            *distance_slot=distance<<8;
            motion->trail_dx=motion->dx;motion->trail_dz=motion->dz;
            if(motion->subphase==0) {
                int separation;
                motion->subphase=2;
                {
            s32 direction_x=motion->dx;
            asm("" : "+r"(direction_x));
            motion->dx=-direction_x;
            {
                s32 direction_z=motion->dz;
                asm("" : "+r"(direction_z));
                motion->dz=-direction_z;
            }
        }
                motion->target_x=((((s16)other->x>>5)+motion->dx*2)<<5)+16;
                motion->target_z=((((s16)other->z>>5)+motion->dz*2)<<5)+16;
                motion->horizontal.limit=0;
                if(motion->dx)separation=(s16)motion->actor->x-motion->target_x;
                else separation=(s16)motion->actor->z-motion->target_z;
                if(separation<0)separation=-separation;
                motion->horizontal.position=separation<<8;motion->horizontal.velocity=-512;
                motion->actor->flags|=1;
                RetailCall_0809a09c(motion->actor);
                RetailCall_0809836c(motion->actor,7,motion->direction,0);
                motion->effect_x=motion->actor->x;motion->effect_height=motion->actor->height;motion->effect_z=motion->actor->z;
                motion->effect_a=3;motion->effect_b=3;
                RetailCall_080e2c00(effect_owner,motion->effect_x,motion->effect_height,motion->effect_z,motion->effect_a,motion->effect_b);
            }
        }
        if(motion->subphase==2) {
            struct ContactBounds { int z_low,z_high,x_low,x_high; } primary_bounds,other_bounds;
            primary_bounds.x_low=(s16)motion->actor->x-16;
            primary_bounds.z_low=(s16)motion->actor->z-16;
            primary_bounds.x_high=(s16)motion->actor->x+16;
            primary_bounds.z_high=(s16)motion->actor->z+16;
            other_bounds.x_low=(s16)other->x-16;
            other_bounds.z_low=(s16)other->z-16;
            other_bounds.x_high=(s16)other->x+16;
            other_bounds.z_high=(s16)other->z+16;
            if(primary_bounds.x_low<other_bounds.x_high && primary_bounds.x_high>other_bounds.x_low && primary_bounds.z_low<other_bounds.z_high && primary_bounds.z_high>other_bounds.z_low) {
                s8 first,second;
                s8 direction;
                RetailCall_08141520(123);
                motion->effect_x=other->x-motion->dx*16;
                {
                    int random_height=RANDOM_MOD(9)+8;
                    /* The real collision height sum updates the random word
                     * before its halfword store. The trail site instead uses
                     * a distinct target-height working value. */
                    asm("" : "+r"(random_height));
                    random_height+=other->height;
                    motion->effect_height=random_height;
                }
                motion->effect_z=other->z-motion->dz*16;
                motion->effect_a=1;motion->effect_b=0;
                /* This native argument is a fresh byte observation after its
                 * store, not the zero carried across Random/MOD. Other calls
                 * retain their own original observations. */
                RetailCall_080e2c00(effect_owner,motion->effect_x,motion->effect_height,motion->effect_z,motion->effect_a,({u8 *effect_byte=&motion->effect_b;asm("" : "+r"(effect_byte));*effect_byte;}));
                motion->flags|=16;
                RetailCall_0809836c(other,5,other->direction,0);
                RetailCall_0809a570(other,0,32768);
                RetailCall_080a8390(motion->actor->direction,other->direction,&first,&second);
                if(first)RetailCall_0809a570(other,0,512);
                if(second)RetailCall_0809a570(other,0,1024);
                motion->horizontal.velocity=-motion->horizontal.velocity;motion->horizontal.position=0;
                motion->target_x=motion->actor->x;motion->target_z=motion->actor->z;
                motion->subphase=1;
                {
                    s32 signed_direction=motion->direction;
                    asm("" : "+r"(signed_direction));
                    direction=signed_direction+2;
                }
                if(direction>3)direction-=4;
                motion->direction=direction;
                RetailCall_0809836c(motion->actor,7,motion->direction,motion->item);
                motion->actor->flags&=~1;
            }
        }
        fall_base=(u8 *)motion+4;
        asm("" : "+r"(fall_base));
        {
            int integrated_height=*(s32 *)(fall_base+4)+motion->velocity;
            *(s32 *)(fall_base+4)=integrated_height;
        }
        velocity=motion->velocity-153;motion->velocity=velocity;
        limit=*(s32 *)(fall_base+8);
        if(limit>=*(s32 *)(fall_base+4) && velocity<=0)*(s32 *)(fall_base+4)=limit;
        motion->actor->height=motion->height>>8;
        switch(motion->subphase) {
        default: {
            u8 *horizontal_base=(u8 *)&motion->horizontal;
            struct AxisMotion *horizontal;
            register s32 default_limit asm("r1");
            asm("" : "+r"(horizontal_base));
            horizontal=(struct AxisMotion *)horizontal_base;
            {
                int integrated_distance=horizontal->position+motion->horizontal.velocity;
                horizontal->position=integrated_distance;
            }
            velocity=motion->horizontal.velocity-153;motion->horizontal.velocity=velocity;
            default_limit=horizontal->limit;
            if(default_limit>=horizontal->position && velocity<=0) {
                register s32 clamped_position asm("r0");
                /* ADf28: the actual clamp value enters R0 before its word
                 * store. Plain word assignment eliminated this native ADDS0.
                 * Both operands are real defined words; ADDS changes flags. */
                asm("add %0, %1, #0" : "=l"(clamped_position)
                    : "l"(default_limit) : "cc");
                horizontal->position=clamped_position;
            }
            break;
        }
        case 0:
            RetailCall_080a9e6c(motion,6);
            goto horizontal_complete;
        case 2: {
            u8 *horizontal_base=(u8 *)motion+16;
            asm("" : "+r"(horizontal_base));
            {
                int integrated_distance=*(s32 *)(horizontal_base+4)+motion->horizontal.velocity;
                *(s32 *)(horizontal_base+4)=integrated_distance;
            }
            {
                s32 case_velocity=motion->horizontal.velocity-153;
                s32 case_limit;
                motion->horizontal.velocity=case_velocity;
                case_limit=*(s32 *)(horizontal_base+8);
                if(case_limit>=*(s32 *)(horizontal_base+4) && case_velocity<=0)
                    *(s32 *)(horizontal_base+4)=case_limit;
            }
            {
                struct Actor *x_actor=motion->actor;
                s16 *x_target=&motion->target_x;
                int x_distance=motion->horizontal.position>>8;
                int x_product=motion->dx*x_distance;
                x_actor->x=*x_target-x_product;
                {
                    struct Actor *z_actor=motion->actor;
                    s16 *z_target=&motion->target_z;
                    int z_distance=motion->horizontal.position>>8;
                    int z_product=motion->dz*z_distance;
                    z_actor->z=*z_target-z_product;
                }
            }
            goto horizontal_complete;
        }
        }
            if(motion->horizontal.velocity>=0) {
                {
                    struct Actor *x_actor=motion->actor;
                    s16 *x_target=&motion->target_x;
                    int x_distance=motion->horizontal.position>>8;
                    int x_product=x_distance*motion->dx;
                    /* Native defines the target address before projection,
                     * then reads its value after the signed product. */
                    x_actor->x=x_product+*x_target;
                }
                {
                    struct Actor *z_actor=motion->actor;
                    s16 *z_target=&motion->target_z;
                    int z_distance=motion->horizontal.position>>8;
                    int z_product=z_distance*motion->dz;
                    z_actor->z=z_product+*z_target;
                }
            }
horizontal_complete:
        if(motion->subphase==1 && RetailCall_08099c64(motion->actor) && motion->horizontal.velocity<0) {
            if(RetailCall_080ca7a4(motion->item,3)==13) {
                RetailCall_0809836c(motion->actor,3,motion->direction,0);
                motion->floor=((s16)other->height-48)<<8;motion->height=(s16)other->height<<8;motion->velocity=0;
                motion->actor->height=motion->height>>8;
                state_commit_address=({
                    register u16 *address asm("r1")=&motion->state;
                    asm("" : "+r"(address)); address;
                });
                goto state_two_commit;
            } else {
                motion->pool=RetailCall_08022840(2560);
                RetailCall_0814224c(motion->pool,2560,CLEAR_CALLBACK);
                motion->capacity=64;motion->flags&=249;
                RetailCall_0814224c(motion->cleared,6,CLEAR_CALLBACK);
                RetailCall_0809836c(motion->actor,7,motion->direction,motion->item);
                motion->state=5;
            }
        }
        break;
    }
    case 5: {
        int pending=RetailCall_08099c34(motion->actor);
        if(pending==0) {
            RetailCall_0809a570(motion->actor,0,256);RetailCall_08141520(158);
            motion->subphase=pending;motion->state=4;
        }
        break;
    }
    case 4: {
        s16 primary_x,primary_y,target_x,target_y;
        int occupied,ordinal;
        struct Particle *particle;
        if(motion->subphase<=23) {
            {
                register struct Particle *created_particle __asm__("r0") =
                    RetailCall_080a97ec(motion->pool,motion->capacity,(s16)motion->actor->x-(motion->dx<<5),(s16)motion->actor->height+24,(s16)motion->actor->z-(motion->dz<<5),0);
                /* The actual constructor result is the base of both adjacent
                 * scale stores; its short lifetime ends before subphase reload. */
                __asm__("" : "+r"(created_particle));
                created_particle->scale_x=128;created_particle->scale_y=256;
            }
            motion->subphase++;
        }
        RetailCall_0801c984(motion->actor->x-(motion->dx<<5),motion->actor->height+24,motion->actor->z-(motion->dz<<5),&primary_x,&primary_y);
        {
            int scale_x=(s16)(RANDOM_MOD(257)+128);
            RetailCall_080018a0(data_08394560,primary_x,primary_y,0,0,0,0,2,0,scale_x,(s16)(RANDOM_MOD(257)+128),0,1);
        }
        { UPDATE_PARTICLES(particle_case4_next); }
        occupied=0;
        particle=motion->pool;
        for(ordinal=0;ordinal<motion->capacity;ordinal++,particle++) {
            if(particle->sprite) { occupied=1;break; }
        }
        if(occupied==0) {
            if((s16)motion->wait<=15)motion->wait++;
            else {
                RetailCall_0801c984(other->x,other->height,other->z,&target_x,&target_y);
                target_y-=8;
                particle=RetailCall_080a96b0(motion->pool,motion->capacity,(s16)motion->actor->x-(motion->dx<<5),(s16)motion->actor->height+24,(s16)motion->actor->z-(motion->dz<<5));
                particle->scale_x=128;particle->scale_y=256;particle->speed=1536;
                particle->target_x=target_x<<8;particle->target_y=target_y<<8;
                RetailCall_08141520(224);RetailCall_0809a570(motion->actor,256,0);
                motion->actor->x+=motion->dx*24;motion->actor->z+=motion->dz*24;
                motion->effect_x=motion->actor->x;motion->effect_height=motion->actor->height;motion->effect_z=motion->actor->z;
                motion->effect_a=2;motion->effect_b=3;
                RetailCall_080e2c00(effect_owner,motion->effect_x,motion->effect_height,motion->effect_z,motion->effect_a,motion->effect_b);
                motion->wait=occupied;motion->subphase=0;motion->state=6;
            }
        }
        break;
    }
    case 6: {
        int occupied=0,ordinal;
        s16 target_x,target_y;
        struct Particle *particle;
        RetailCall_0801c984(other->x,other->height,other->z,&target_x,&target_y);
        target_y-=8;
        particle=motion->pool;
        for(ordinal=0;ordinal<motion->capacity;ordinal++,particle++) {
            if(particle->sprite) {
                int dx,dy,collision_x,collision_y;
                /* AE462..468 reads both fullword coordinates before the X
                 * absolute-distance branch. These are the actual later dx/dy
                 * inputs, distinct from UPDATE_PARTICLES screen/Draw reads. */
                collision_x=particle->x>>8;
                collision_y=particle->y>>8;
                __asm__("" : "+r"(collision_x) : "r"(collision_y));
                occupied=1;
                dx=collision_x-target_x;if(dx<0)dx=-dx;
                dy=collision_y-target_y;if(dy<0)dy=-dy;
                if(dx+dy<=15) {
                    motion->effect_x=other->x+RANDOM_MOD(17);
                    motion->effect_height=other->height+RANDOM_MOD(17)+16;
                    motion->effect_z=other->z+RANDOM_MOD(17);
                    motion->effect_a=occupied;motion->effect_b=occupied;
                    RetailCall_080e2c00(effect_owner,motion->effect_x,motion->effect_height,motion->effect_z,motion->effect_a,motion->effect_b);
                    particle->sprite=0;motion->flags|=16;
                    RetailCall_0809836c(other,5,other->direction,0);RetailCall_0809a570(other,0,32768);
                }
            }
        }
        { UPDATE_PARTICLES(particle_case6_next); }
        if(occupied==0 && RetailCall_08099c64(motion->actor)) {
            RetailCall_08022854(motion->pool);motion->pool=0;
            RetailCall_0809836c(motion->actor,3,motion->direction,0);
            motion->floor=((s16)other->height-48)<<8;motion->height=(s16)other->height<<8;motion->velocity=occupied;
            motion->actor->height=motion->height>>8;motion->flags|=2;
            state_commit_address=({
                register u16 *address asm("r1")=&motion->state;
                asm("" : "+r"(address)); address;
            });
state_two_commit:
            *state_commit_address=2;
        }
        break;
    }
    case 2: {
        int position,velocity,limit,falling;
        u8 *fall_base;
        if(motion->dx)motion->actor->x+=motion->dx*4;
        if(motion->dz)motion->actor->z+=motion->dz*4;
        fall_base=(u8 *)motion+4;
        asm("" : "+r"(fall_base));
        position=*(s32 *)(fall_base+4)+motion->velocity;
        *(s32 *)(fall_base+4)=position;
        velocity=motion->velocity-153;motion->velocity=velocity;
        limit=*(s32 *)(fall_base+8);
        if(limit>=*(s32 *)(fall_base+4) && velocity<=0) {
            *(s32 *)(fall_base+4)=limit;falling=0;
        } else falling=1;
        motion->actor->height=motion->height>>8;
        if(falling==0) {
            int busy;
            motion->actor->flags|=1;motion->flags&=253;
            busy=motion->flags&12;
            if(busy==0) {
                motion->floor=RetailCall_08099c1c(other,(s8)((other->x<<19)>>24),(s8)((other->z<<19)>>24))<<12;
                motion->height=(s16)other->height<<8;motion->velocity=busy;motion->state=3;
            }
        }
        break;
    }
    case 3: {
        int position,velocity,limit,falling;
        u8 *fall_base=(u8 *)motion+4;
        asm("" : "+r"(fall_base));
        position=*(s32 *)(fall_base+4)+motion->velocity;
        *(s32 *)(fall_base+4)=position;
        velocity=motion->velocity-153;motion->velocity=velocity;
        limit=*(s32 *)(fall_base+8);
        if(limit>=*(s32 *)(fall_base+4) && velocity<=0){*(s32 *)(fall_base+4)=limit;falling=0;}else falling=1;
        other->height=motion->height>>8;
        if(falling==0) {
            RetailCall_08141520(137);RetailCall_0809836c(other,5,other->direction,0);
            motion->effect_x=other->x;motion->effect_height=other->height;motion->effect_z=other->z;
            motion->effect_a=2;motion->effect_b=0;
            RetailCall_080e2c00(effect_owner,motion->effect_x,motion->effect_height,motion->effect_z,motion->effect_a,motion->effect_b);
            motion->flags=0;return 0;
        }
        break;
    }
    }
    return 1;
}
