typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
struct ProjectedPoint { u16 x, y, depth; };
struct BattleCoordinateNode { u8 unknown00[8]; s16 x, height, y; };
struct CoordinateStep { s32 target_x,target_y,current_x,current_y,angle,rate,step; };
struct BattleCoordinateProgress {
    s16 x,y;
    struct CoordinateStep interpolation;
    struct BattleCoordinateNode *node;
    s32 divisor;
    u16 offset_x,offset_y;
    u8 flags;
};
extern struct BattleCoordinateProgress BattleCoordinateProgress;
extern void ProjectBattleCoordinate(s32,s32,s32,u16 *,u16 *,u16 *);
extern u32 GetBattleCoordinateAngle(s16,s16);
extern s32 DivideBattleCoordinate(s32,s32);
extern void AdvanceBattleCoordinateInterpolation(struct CoordinateStep *);
extern void PublishBattleCoordinates(s32,s16);
static inline u16 WrappedCoordinateMagnitude(s32 delta)
{
    u16 magnitude;
    if(delta<0) magnitude=-delta;
    else magnitude=delta;
    /* The native helper-shaped result is first LOW16 unsigned, then the
     * caller interprets that result as signed16 (including -32768). */
    asm("" : "+r"(magnitude));
    return magnitude;
}
/* This operational pending step is called by the battle controller; the
   projection/interpolation implementations stay behind their existing ABI. */
u32 AdvanceProjectedBattleCoordinate(void) __asm__("CoreFrontier_0009CAF4");
u32 AdvanceProjectedBattleCoordinate(void)
{
    struct ProjectedPoint projected;
    u16 delta_x,delta_y;
    register s32 abs_x asm("r5");
    register s32 abs_y asm("r4");
    s16 largest;
    register s32 chosen asm("r0");
    register u32 shifted_x asm("r1");
    s32 signed_x;
    s32 signed_y;
    {
    struct BattleCoordinateProgress *state=&BattleCoordinateProgress;
    struct BattleCoordinateNode *node=state->node;
    s32 px=node->x, ph=node->height, py=node->y;
    register u16 *y_out asm("r5");
    u32 y_added;
    asm("" : "+l" (px), "+l" (ph), "+l" (py));
    y_out=&projected.y;
    asm("" : "+r" (y_out));
    ProjectBattleCoordinate(px,ph,py,
                           &projected.x,y_out,&projected.depth);
    {
        register u16 *x_store asm("r2")=&projected.x;
        register u16 *x_read asm("r1")=x_store;
        register u32 x_offset asm("r0");
        /* Native CB18..CB22 has distinct initialized address roles:
         * R2 survives to the store while R1 supplies the halfword load. */
        asm("" : "+r"(x_store), "+r"(x_read));
        x_offset=state->offset_x;
        asm("" : "+r"(x_offset));
        *x_store=x_offset+*x_read;
    }
    y_added=state->offset_y+*y_out;
    *y_out=y_added;
    state->interpolation.target_x=(s16)projected.x<<8;
    state->interpolation.target_y=(s16)*y_out<<8;
    /* Native CB40..CB52 keeps the shifted word until both its low16
     * snapshot and signed working value are defined. */
    shifted_x=(u32)(projected.x-(u16)state->x)<<16;
    asm("" : "+r"(shifted_x));
    delta_y=y_added-state->y;
    }
    delta_x=shifted_x>>16;
    signed_x=(s32)shifted_x>>16;
    abs_x=signed_x;
    asm("" : "+r"(abs_x));
    if(signed_x<0) abs_x=-signed_x;
    signed_y=(s16)delta_y;
    abs_y=signed_y;
    asm("" : "+r"(abs_y));
    if(signed_y<0) abs_y=-signed_y;
    if(abs_x>abs_y) {
        chosen=signed_x;
        asm("" : "+r"(chosen));
    } else {
        chosen=signed_y;
        asm("" : "+r"(chosen));
    }
    largest=WrappedCoordinateMagnitude(chosen);
    if(largest<=1) {
        BattleCoordinateProgress.flags &= 0xFE;
        return 0;
    }
    {
    struct BattleCoordinateProgress *state=&BattleCoordinateProgress;
    if(!(state->flags & 1)) {
        state->interpolation.angle=(u16)GetBattleCoordinateAngle(
            (s16)delta_x>>8,(s16)delta_y>>8)>>8;
        state->interpolation.current_x=state->x<<8;
        state->interpolation.current_y=state->y<<8;
        state->flags |= 1;
    }
    state->x=state->interpolation.current_x>>8;
    state->y=state->interpolation.current_y>>8;
    state->interpolation.step=DivideBattleCoordinate(largest<<8,state->divisor);
    if(state->interpolation.step<=255)
        state->interpolation.step=256;
    if(largest<=7) {
        state->interpolation.rate=100-(largest*100)/8;
        if(state->interpolation.rate<=9)
            state->interpolation.rate=10;
    } else state->interpolation.rate=10;
    }
    {
    struct BattleCoordinateProgress *state=&BattleCoordinateProgress;
    AdvanceBattleCoordinateInterpolation(&state->interpolation);
    {
        register u32 x_bits asm("r0")=(u32)state->interpolation.current_x<<8;
        register u32 y_bits asm("r1")=(u32)state->interpolation.current_y<<8;
        /* Both actual scaled words exist before either final signed shift,
         * matching CC1E..CC28. The helper still receives signed16 values. */
        asm("" : "+r"(x_bits), "+r"(y_bits));
        PublishBattleCoordinates((s32)x_bits>>16,(s32)y_bits>>16);
    }
    }
    return 1;
}
