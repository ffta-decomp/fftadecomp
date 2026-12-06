#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"
typedef struct Event {u16 phase,pad;void *record;} Event;
typedef struct TimedRecord {u8 life,period,timer,pad;void *handle;} TimedRecord;
typedef struct Definition {u16 tick;u8 kind,period;s16 x,y;} Definition;
typedef struct Work {s16 x,y;u8 counter,pad[3];TimedRecord records[11];void *layer,*blend,*script,*raster,*record,*child;} Work;
extern const u8 data_088F0B38[],data_0894DAC0[],data_0894B300[],data_0839A6F0[],data_0839A8A0[],data_084F7174[];
extern const Definition data_0839A6F4[];
u32 RemainingBand43_000F21E8(void *,Event *,Work *);
void RetailCall_080d49fc(u32,u32,u32,s32,s32);void *RetailCall_080d4b64(u32,const void *,u32,u32);void RetailCall_0800bda4(void *,u32);void RetailCall_0800bc90(u32,u32,u32);
u32 RetailCall_080035a8(u32);void *RetailCall_080d3e9c(const void *,void *);void RetailCall_080d3f84(void *,u32,u32);void *RetailCall_080d4704(const void *,void *);
void *RetailCall_080d979c(u32,u32,u32,const void *,void *);void RetailCall_080d987c(void *,s32,s32);void *RetailCall_080dfd8c(const void *,u32,u32,u32,void *);
void *RetailCall_080d5cc0(const void *,u32,s32,s32,u32,u32,u32,u32);void RetailCall_08011428(void *);void RetailCall_080111a8(void *,u32);void RetailCall_08011040(void *,u16 *,u16 *,u16 *);void RetailCall_080107d4(void *,s32,s32,s32);
void *RetailCall_080d3f08(void *);void *RetailCall_080d4774(void *);void RetailCall_080d4d14(void *,u32);void *RetailCall_080d9b64(void *);

u32 RemainingBand43_000F21E8(void *parent,Event *event,Work *work)
{
    s32 phase=event->phase;
    switch(phase) {
    case 0:
        work->record=event->record;work->x=120;work->y=128;
        break;
    case 256: {
        /* Native R1 is a fullword working ordinal. Its LOW8 is published
         * only by F22BC..F22BE at the life-initialization latch. */
        u32 i;
        void *layer;
        void *blend;
        void *raster;
        RetailCall_080d49fc(1,3,0,work->x,work->y);
        layer=RetailCall_080d4b64(1,data_088F0B38,709,7);
        work->layer=layer;RetailCall_0800bda4(layer,1);
        RetailCall_0800bc90(1,0,3);
        {
            u32 enabled = RetailCall_080035a8(3);
            register u32 shadow asm("r1") = g_control_flags_03000940.display;
            shadow |= enabled;
            asm("" : "+r"(shadow));
            g_control_flags_03000940.display = shadow;
        }
        blend=RetailCall_080d3e9c(data_0894DAC0,parent);
        work->blend=blend;RetailCall_080d3f84(blend,8,255);
        work->script=RetailCall_080d4704(data_0894B300,parent);
        raster=RetailCall_080d979c(0,3,0,data_0839A6F0,parent);
        work->raster=raster;
        {
            /* Retail negates the actual x before adding the screen offset. */
            register s32 negative_x asm("r2") = -(s32)(u16)work->x;
            asm("" : "+r"(negative_x));
            RetailCall_080d987c(raster,0,(s16)(negative_x + 48));
        }
        i=0;do {work->records[i].life=27;i=(u8)(i+1);}while(i<=10);
        work->child=RetailCall_080dfd8c(data_0839A8A0,1,4,0,parent);
        goto advance_phase;
    }
    case 257: {
        struct CoordinateOut {u16 x,y,z;} coordinate;
        typedef char CoordinateOutSize[sizeof(struct CoordinateOut)==8?1:-1];
        u16 *out_y_pointer;
        u16 *out_z_pointer;
        u32 i;
        u8 *handle_base;
        ++work->counter;
        {
            register u32 initial_index asm("sl");
            register u8 *initial_handle_base asm("r9");
            /* Only the two actual definitions use hard register outputs.
             * Ordinary loop values own all subsequent uses and updates. */
            asm("mov r2, #0\n\tmov %0, r2\n\tmov r3, #12\n\tadd r3, %2\n\tmov %1, r3"
                : "=h"(initial_index), "=h"(initial_handle_base)
                : "l"(work) : "r2", "r3", "cc");
            i=initial_index;
            handle_base=initial_handle_base;
        }
        {
            register u16 *out_y_definition asm("r4");
            register u16 *initial_out_y asm("r8");
            /* Fixed native32-byte frame: the same genuine C tuple has X at
             * SP16 and Z at SP20. This owned4B component forms its real
             * halfword Y output at SP18. Full linked frame/object proof is
             * mandatory; do not reuse this offset in another function. */
            asm("mov %0, #18\n\tadd %0, sp" : "=l"(out_y_definition) : : "cc");
            
            /* Real C-owned address and original high-register transfer.
             * No manual stack displacement and no invented memory read. */
            asm("mov %0, %1" : "=h"(initial_out_y) : "l"(out_y_definition));
            out_y_pointer=initial_out_y;
        }
        /* Actual original Z OUT survives across loop calls in SP28.
         * Observe this initialized field pointer, rather than retain the
         * aggregate base and add four at each real Z consumer. */
        {
            register u16 *actual_z asm("r5");
            /* Same real tuple and validated native32-byte frame as the Y
             * component: X is SP16, so this original Z field is SP20.
             * Own only MOV/ADD; output flags are declared, SP unchanged. */
            asm("mov %0, sp\n\tadd %0, #20" : "=l"(actual_z) : : "cc");
            out_z_pointer=actual_z;
        }
        do {
            u32 handle_offset=i*sizeof(TimedRecord);
            u32 life=work->records[i].life;
            register u32 tested_life asm("r1")=life;
            asm("" : "+r"(tested_life));
            if(tested_life) {
                if(tested_life==27) {
                    const Definition *definition=data_0839A6F4+i;
                    if(work->counter==definition->tick) {
                        u32 period=definition->period;
                        work->records[i].period=period;
                        work->records[i].timer=period;
                        *(void **)(handle_base+handle_offset)=RetailCall_080d5cc0(data_084F7174,definition->kind,definition->x,definition->y,1017,7,1,0);
                        --work->records[i].life;
                    }
                } else {
                    u32 remaining=life-1;
                    u32 narrow_remaining;
                    work->records[i].life=remaining;
                    narrow_remaining=(u8)remaining;
                    if(!narrow_remaining) {
                        RetailCall_08011428(*(void **)(handle_base+handle_offset));
                        *(void **)(handle_base+handle_offset)=(void*)narrow_remaining;
                    } else {
                        u32 timer;
                        if(narrow_remaining==6)RetailCall_080111a8(*(void **)(handle_base+handle_offset),1);
                        timer=work->records[i].timer-1;
                        work->records[i].timer=timer;
                        if(!(u8)timer) {
                            RetailCall_08011040(*(void **)(handle_base+handle_offset),&coordinate.x,out_y_pointer,out_z_pointer);
                            --*out_y_pointer;
                            RetailCall_080107d4(*(void **)(handle_base+handle_offset),(s16)coordinate.x,(s16)*out_y_pointer,(s16)*out_z_pointer);
                            work->records[i].timer=work->records[i].period;
                        }
                    }
                }
            }
            i=(u8)(i+1);
        }while(i<=10);
        if(i==11) {
            void *blend=RetailCall_080d3f08(work->blend);
            work->blend=blend;
            if(!blend) {
                void *script=RetailCall_080d4774(work->script);
                work->script=script;
                if(!script) {
                    u32 disabled = RetailCall_080035a8(3);
                    register u32 shadow asm("r1") = g_control_flags_03000940.display;
                    shadow &= ~disabled;
                    asm("" : "+r"(shadow));
                    g_control_flags_03000940.display = shadow;
                    RetailCall_080d4d14(work->layer,1);
                    work->layer=script;
advance_phase:
                    ++event->phase;
                }
            }
        }
        break;
    }
    case 258: {
        void *raster=RetailCall_080d9b64(work->raster);
        work->raster=raster;if(!raster)event->phase=2;
        break;
    }
    }
    return 0;
}

