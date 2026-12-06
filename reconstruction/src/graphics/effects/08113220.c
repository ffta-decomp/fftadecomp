#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h"
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/control_flags.h"
typedef struct Event {u16 phase;} Event;
typedef struct Ramp {u16 value;s16 remaining,error;u16 step,period,magnitude;} Ramp;
typedef struct Row {u8 redirected,pad1[3];void *sprite;u8 kind,pad9;s16 dx,dy;u8 steps_x,steps_y;Ramp x,y;} Row;
typedef struct Work {s16 tick;u8 opaque2[4],created,pad7;Row rows[16];Ramp window_ramp;void *background,*sequence,*sequence2,*window,*extra;} Work;
/* A sliding address view, not a new owned stack or work object. */
typedef struct RowAddressView {u8 prefix[8];Row row;} RowAddressView;
typedef struct Cue {u8 time,kind;s16 x,y;s8 dx,dy;u8 steps_x,steps_y;u16 opaque10;} Cue;
void RetailCall_0814186c(const void*,void*,u32);void RetailCall_080d7220(const void*,u32,u32,u32,u32,u32);
void *RetailCall_080d3e9c(const void*,void*);void *RetailCall_080d3f08(void*);void *RetailCall_080d4704(const void*,void*);void *RetailCall_080d4774(void*);
void *RetailCall_080dfd8c(const void*,u32,u32,u32,void*);void RetailCall_081130b8(Row*,u32);
void RetailCall_080e0608(Ramp*,s32,s32,u16);void RetailCall_080e064c(Ramp*);u32 RetailCall_080e0690(const Ramp*);
void *RetailCall_080d5cc0(const void*,u32,s32,s32,u16,u8,u8,u8);
void RetailCall_0801121c(void*,s32);void RetailCall_08011058(void*,s32);void RetailCall_08011014(void*,u32);
void *RetailCall_080dab84(u32,u32,u32,void*);void RetailCall_080d9ba8(void*,u32);void *RetailCall_080d9b64(void*);
void RetailCall_080dac40(void*,u32,u32,u32);u8 *RetailCall_080dabb4(void*);
u32 RetailCall_080035a8(u32);u32 RetailCall_080035d0(u32);
u32 RetailCall_08141860(s32,s32);u32 RetailCall_08007a60(u32);u32 RetailCall_08007a4c(u32);
extern const Cue EffectCues[] asm("data_083A3638");
extern u8 EffectPaletteBytes[] asm("data_03003920");
extern const u8 EffectProgramBytes[] asm("data_088F5F08");
extern const u8 EffectBackgroundBytes[] asm("data_0894D69C");
extern const u8 EffectFirstSequenceBytes[] asm("data_0894BDA0");
extern const u8 EffectExtraDescriptorBytes[] asm("data_083A37C0");
extern const u8 EffectSpriteDescriptorBytes[] asm("data_08505B84");
extern const u8 EffectSecondSequenceBytes[] asm("data_0894BDC8");

#define CONTROL (g_control_flags_03000940.display)
#define CUES EffectCues
typedef char RowMustBe40[(sizeof(Row)==40)?1:-1];
typedef char WorkMustBe680[(sizeof(Work)==680)?1:-1];
s32 RemainingBand43_00113220(void *parent,Event *event,Work *work)
{
    u16 zero;
    switch(event->phase) {
    case 0:
        zero=0;
        RetailCall_0814186c(&zero,EffectPaletteBytes,0x01000010);
        break;
    case 1:
        break;
    case 256:
        RetailCall_080d7220(EffectProgramBytes,0,2,0,0,0);
        work->background=RetailCall_080d3e9c(EffectBackgroundBytes,parent);
        work->sequence=RetailCall_080d4704(EffectFirstSequenceBytes,parent);
        work->extra=RetailCall_080dfd8c(EffectExtraDescriptorBytes,2,4,0,parent);
        event->phase++;
        break;
    case 257: {
        u8 created;
        u32 next_tick;
        RetailCall_081130b8(work->rows,16);
        created=work->created;
        if(created<=15) {
            const Cue *cue=({
                const Cue *base=CUES;
                u32 byte_offset;
                /* Native table base is loaded before the actual 12-byte index scale. */
                asm("" : "+r"(base));
                byte_offset=(u32)created*sizeof(Cue);
                asm("" : "+r"(byte_offset));
                (const Cue*)(byte_offset+(u32)base);
            });
            if(cue->time<=work->tick) {
                /* Independent phase-257 offset survives two ramps and the constructor, ending at handle storage. */
                register u32 row_offset asm("r5");
                RowAddressView *view;
                u8 *ramp_cursor;
                void *sprite;
                void **slot;
                row_offset=(u32)created*sizeof(Row);
                /* Native retains the byte offset after row OUT calls die. */
                asm("" : "+r"(row_offset));
                view=(RowAddressView*)((u8*)work+row_offset);
                asm("" : "+r"(view));
                view->row.kind=cue->kind;
                view->row.dx=cue->dx;
                view->row.dy=cue->dy;
                view->row.steps_x=cue->steps_x;
                view->row.steps_y=cue->steps_y;
                ramp_cursor=({
                    u32 byte_offset=row_offset+8;
                    /* This offset is distinct from the retained row stride value. */
                    asm("" : "+r"(byte_offset));
                    (u8*)(byte_offset+(u32)work);
                });
                /* Native OUT cursor has a different lifetime from the field prefix. */
                asm("" : "+r"(ramp_cursor));
                RetailCall_080e0608((Ramp*)(ramp_cursor+16),cue->x,(s16)((u16)cue->x+cue->dx),cue->steps_x);
                ramp_cursor+=28;
                RetailCall_080e0608((Ramp*)ramp_cursor,cue->y,(s16)((u16)cue->y+cue->dy),cue->steps_y);
                sprite=RetailCall_080d5cc0(EffectSpriteDescriptorBytes,view->row.kind,cue->x,cue->y,648,9,1,0);
                asm("" : "+r"(row_offset));
                slot=({
                    void **base=(void**)((u8*)work+12);
                    /* The handle base is formed after construction, before adding the saved offset. */
                    asm("" : "+r"(base));
                    (void**)((u8*)base+row_offset);
                });
                *slot=sprite;
                RetailCall_0801121c(sprite,-1);
                RetailCall_08011058(*slot,-1);
                work->created++;
            }
        }
        next_tick=(u16)work->tick+1;
        work->tick=next_tick;
        if((s16)next_tick<=159) break;
        work->window=RetailCall_080dab84(0,0,0,parent);
        g_control_flags_03000940.win0h_hi=0;
        g_control_flags_03000940.win0h_lo=0;
        g_control_flags_03000940.win0v_hi=0;
        g_control_flags_03000940.win0v_lo=160;
        g_control_flags_03000940.winin_lo=63&~RetailCall_080035d0(2);
        g_control_flags_03000940.winout_lo=63;
        CONTROL|=0x2000;
        RetailCall_080d9ba8(work->window,1);
        RetailCall_080e0608(&work->window_ramp,0,160,20);
        work->sequence2=RetailCall_080d4704(EffectSecondSequenceBytes,parent);
        event->phase++;
        break;
    }
    case 258: {
        /* D01: empty and bounds are SI spill pseudos; reload allocates ascending pseudo IDs.
           The native frame puts empty at SP24 and bounds at SP28. */
        u8 empty;
        u8 index;
        u8 *bounds;
        void **sprite_base;
        RetailCall_081130b8(work->rows,16);
        if((u8)RetailCall_080e0690(&work->window_ramp)==0) {
            RetailCall_080e064c(&work->window_ramp);
            RetailCall_080dac40(work->window,120,80,work->window_ramp.value);
        } else {
            u32 clear_mask=RetailCall_080035a8(2);
            u32 display=CONTROL;
            register u32 keep_mask asm("r0");
            display &= ~clear_mask;
            keep_mask=0xdfff;
            /* Native defines the final mask after the actual display BIC value. */
            asm("" : "+r"(keep_mask) : "r"(display));
            CONTROL=display&keep_mask;
        }
        bounds=RetailCall_080dabb4(work->window);
        index=0;
        empty=0;
        sprite_base=&work->rows[0].sprite;
        do {
            /* D01 allocation maps this evolving native R6 word to R7 and field-prefix to R6.
               Bind only this actual initialized phase-258 word through its two ramp consumers. */
            register u32 row_offset asm("r6")=({
                register u32 five_index asm("r0")=(u32)index*5;
                /* The initialized R0 scale has one immediate real R6 consumer and no intervening effects. */
                five_index<<3;
            });
            void **slot;
            /* This actual initialized R6 word is consumed by the slot, then mutated into the OUT cursor.
               The pre-C20 generic pseudo boundary no longer defines its carrier or lifetime. */
            slot=(void**)((u8*)sprite_base+row_offset);
            if(*slot==0) {
                empty++;
            } else {
                RowAddressView *view=(RowAddressView*)((u8*)work+row_offset);
                asm("" : "+r"(view));
                if(view->row.redirected==0) {
                    register s32 x asm("r3"),y asm("r1");
                    register u32 scaled_y asm("r0");
                    register u8 *edge asm("r2");
                    x=(s16)view->row.x.value;
                    y=(s16)view->row.y.value;
                    scaled_y=(u32)y*2;
                    /* Native snapshots and their actual scaled index coexist before the bounds-base load. */
                    asm("" : "+r"(x), "+r"(y), "+r"(scaled_y));
                    edge=(u8*)(scaled_y+(u32)bounds);
                    if(x>=edge[1]) {
                        register u32 upper_bound asm("r0");
                        /* Mixed 2B: upper_bound = edge[0]. This defines the real output by an actual load. */
                        asm("ldrb %0, [%1]" : "=l"(upper_bound) : "l"(edge), "m"(*edge));
                        if(x<(s32)upper_bound) {
                        u32 angle=({
                            register s32 relative_x asm("r0")=x-120;
                            y-=80;
                            /* Both native full-word differences exist before either signed projection. */
                            /* Native R2 still holds the actual edge base throughout this preparation. */
                            asm("" : "+r"(relative_x), "+r"(y) : "r"(edge));
                            (u16)RetailCall_08141860((s16)relative_x,(s16)y)>>8;
                        });
                        register u32 dx asm("r5")=RetailCall_08007a60(angle);
                        register u32 dy asm("r4");
                        s32 shifted_x;
                        /* Native captures each complete helper return before LOW16 normalization. */
                        asm("" : "+r"(dx));
                        dx=(u16)dx;
                        dy=RetailCall_08007a4c(angle);
                        asm("" : "+r"(dy));
                        dy=(u16)dy;
                        view->row.dx=dx;
                        view->row.dy=dy;
                        view->row.steps_x=1;
                        view->row.steps_y=1;
                        RetailCall_08011014(*slot,view->row.kind+3);
                        shifted_x=view->row.x.value<<6;
                        view->row.x.value=shifted_x;
                        view->row.y.value<<=6;
                        /* The same C working word now expresses both native additions. */
                        row_offset+=8;
                        row_offset+=(u32)work;
                        /* This initialized cursor coexists with the actual signed target at the joint boundary below. */
                        {
                            Ramp *out=(Ramp*)(row_offset+16);
                            s32 start=(s16)view->row.x.value;
                            /* The native return word itself becomes the signed target carrier. */
                            dx=(s16)dx;
                            asm("" : "+r"(dx), "+r"(row_offset) : "r"(out), "r"(start));
                            dx+=shifted_x;
                            dx=(s16)dx;
                            RetailCall_080e0608(out,start,(s32)dx,1);
                        }
                        row_offset+=28;
                        /* Keep the updated cursor and signed Y target together at their real shared consumer boundary. */
                        {
                            /* Native keeps the actual cursor until the final call argument formation. */
                            s32 start=(s16)view->row.y.value;
                            dy=(s16)dy;
                            asm("" : "+r"(dy), "+r"(row_offset) : "r"(start));
                            {
                                register u32 current_y asm("r2")=view->row.y.value;
                                /* Native reload at 13576 has its own actual R2 interval, after DY conversion. */
                                asm("" : "+r"(current_y));
                                dy+=current_y;
                            }
                            dy=(s16)dy;
                            RetailCall_080e0608((Ramp*)row_offset,start,(s32)dy,1);
                        }
                        {
                            register u32 redirected asm("r3")=1;
                            /* Mixed 2B: view->row.redirected = 1, exact single-byte memory output. */
                            asm volatile("strb %1, [%2, #8]" : "=m"(view->row.redirected)
                                         : "l"(redirected), "l"(view));
                        }
                        }
                    }
                }
            }
            index++;
        } while(index<=15);
        {
            register u32 empty_count asm("r4")=empty;
            /* Separate actual post-loop reload from the loop's byte-width spill updates. */
            asm("" : "+r"(empty_count));
            if(empty_count>15) {
                register Event *active_event asm("r1")=event;
                /* Native phase-258 increment has its own R1 reload/write, outside the R2 tail join. */
                asm("" : "+r"(active_event));
                active_event->phase++;
            }
        }
        break;
    }
    case 259:
        work->background=RetailCall_080d3f08(work->background);
        if(work->background!=0) break;
        work->sequence=RetailCall_080d4774(work->sequence);
        if(work->sequence!=0) break;
        work->sequence2=RetailCall_080d4774(work->sequence2);
        if(work->sequence2!=0) break;
        work->window=RetailCall_080d9b64(work->window);
        if(work->window!=0) break;
        {
            register u32 completed_phase asm("r0")=2;
            register Event *final_event asm("r2")=event;
            /* Native joins phase-256 writeback using these two actual final-store values. */
            asm("" : "+r"(completed_phase), "+r"(final_event));
            final_event->phase=completed_phase;
        }
        break;
    }
    return 0;
}
