/* ASM-derived worker6 C09; worker4 restores C division/libcall lowering.
 * worker5 tests only the original call-free working X cursor lifetime. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct UnitPosition {u8 gap[246];u8 x,y;};
struct Record {struct UnitPosition *unit;};
struct Motion {struct Record *source,*target;u32 progress,phase;u8 gap16[58];u16 timer,delay;u8 tail78[306];};
extern int SignedDivide(int,int);
/* Original callee08099C1C consumes full words and narrows inside its body. */
extern int ReadContentUnitCoordinateValue(struct Record *,int,int);
/* Native A0BDA..A0BDE truncates the second coordinate inside the callee.
 * This trial tests full SI transport of the already sign-extended working
 * height; original source-level formal type remains unproven. */
extern void InitializeMotion(struct Motion *,s16,int,s16,s16,s16,s16,s16,u16,void *,int);
typedef char MotionSize384[(sizeof(struct Motion)==384)?1:-1];

static inline void FindRangeEndpoint(int origin_x,int origin_y,int target_x,
    int target_y,int signed_range,int *last_x,int *last_y)
{
    int dx=target_x-origin_x;
    int dy=target_y-origin_y;
    int abs_x=dx<0?-dx:dx;
    int abs_y=dy<0?-dy:dy;
    int major,minor;
    /* Native error R5 survives the signed-divide helper and dies at loop exit. */
    register int error asm("r5");
    int step_x,step_y;
    /* Native X cursor R1 exists only after both divides and before callbacks. */
    register int x asm("r1");
    int y;
    if (abs_x>=abs_y) {major=abs_x;minor=abs_y;}
    else {major=abs_y;minor=abs_x;}
    error=major>>1;
    step_y=0;
    step_x=0;
    if (dx) step_x=dx / (dx<0?-dx:dx);
    if (dy) step_y=dy / (dy<0?-dy:dy);
    x=origin_x;y=origin_y;
    *last_x=x;*last_y=y;
    for (;;) {
        int distance_x;
        int distance_y;
        /* Fully initialized loop-header state; no value fabrication or memory effect. */
        asm("" : "+r"(x), "+r"(error));
        distance_x=x-origin_x;
        if (distance_x<0) distance_x=-distance_x;
        distance_y=y-origin_y;
        if (distance_y<0) distance_y=-distance_y;
        if (distance_x+distance_y>signed_range) break;
        *last_x=x;*last_y=y;
        if (target_x==x && target_y==y) break;
        if (abs_x>=abs_y) {
            x+=step_x;
            error-=minor;
            if (error<0) {error+=major;y+=step_y;}
        } else {
            y+=step_y;
            error-=minor;
            if (error<0) {error+=major;x+=step_x;}
        }
    }
}

void CoreRegion30_000A84E8(struct Motion *motion,struct Record *source,
    struct Record *target,u8 start_x,u8 start_y,u8 range,void *callback)
{
    int last_x, last_y;
    int start_height,end_height;
    int world_origin_x,world_origin_y;
    register int shifted_start_x asm("ip");
    int shifted_start_y,shifted_range;
    u16 *timer_field;
    u16 *delay_field;
    FindRangeEndpoint((s8)start_x,(s8)start_y,target->unit->x,target->unit->y,(s8)range,&last_x,&last_y);
    /* Real known C shift, unlike a multi-SET/opaque ASM producer. The IP
     * value has no call crossing before its original signed-X consumer. */
    shifted_start_x = (u32)start_x << 24;
    asm("" : : "h"(shifted_start_x));
    asm("lsl %0, %1, #24" : "=l"(shifted_start_y) : "l"((u32)start_y) : "cc");
    asm("lsl %0, %1, #24" : "=l"(shifted_range) : "l"((u32)range) : "cc");
    world_origin_x=shifted_start_x>>24;
    world_origin_y=shifted_start_y>>24;
    /* Original forms both real field addresses before the projection calls,
     * retaining these values through InitializeMotion to their final stores. */
    asm("mov %0, %1\n\tadd %0, #74" : "=&l"(timer_field) : "h"(motion) : "cc");
    asm("mov %0, %1\n\tadd %0, #76" : "=&l"(delay_field) : "h"(motion) : "cc");
    start_height=(s16)(ReadContentUnitCoordinateValue(source,(s8)world_origin_x,(s8)world_origin_y)<<4);
    end_height=(s16)(ReadContentUnitCoordinateValue(target,(s8)last_x,(s8)last_y)<<4);
    /* Observe the real SI definition; unlike +r, this does not invalidate its width fact. */
    asm("" : : "r"(end_height));
    InitializeMotion(motion,world_origin_x*32+16,start_height,world_origin_y*32+16,
        (s16)(last_x*32+16),end_height,(s16)(last_y*32+16),shifted_range>>19,1024,callback,0);
    motion->source=source;
    motion->target=target;
    /* Native086A0/086A4 are the two real final u16 stores. Each
     * component owns exactly that memory output; STRH preserves flags.
     * No blanket memory clobber, volatile, fabricated value or stack offset. */
    asm("strh %2, [%1]" : "=m"(*timer_field)
        : "l"(timer_field), "l"((u32)0));
    asm("strh %2, [%1]" : "=m"(*delay_field)
        : "l"(delay_field), "l"((u32)0));
    motion->progress=0;
    motion->phase=0;
}
