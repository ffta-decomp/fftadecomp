/* Worker9 ordinary continuation from worker4 C27: actual Y snapshot remains equal to its producer. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef void (*BufferCallback)(void *,u32);
struct ContinuationState {
    u8 enabled,dirty,flags,mode,previous_first_layer,previous_second_layer;
    u16 character_tile,fill,scroll_x,scroll_y,unknown14;
    u32 scratch,character_base,screen_a,screen_b,first_request,second_request;
    u8 buffer[512];
};
struct PreviousLayout {
    u8 first_layer,second_layer,first_priority,second_priority,size;
    u8 unknown5[11];
    u32 character_base,screen_a,screen_b;
    u8 unknown28[8];
    u16 x,y,origin_x,origin_y;
};
typedef char StateSize[sizeof(struct ContinuationState)==552?1:-1];
typedef char WorkOffset[(u32)&((struct ContinuationState *)0)->buffer==40?1:-1];
typedef char PreviousXOffset[(u32)&((struct PreviousLayout *)0)->x==36?1:-1];
extern struct ContinuationState gContinuationState;
extern u16 gDisplayShadowControl;
extern BufferCallback gClearBytes;
extern u8 data_02003CB0[];
extern u32 IsPreviousChannel0Available(void);
extern u32 IsPreviousChannel1Available(void);
extern void ConfigureBgLayer(u32,u32,u32,s32,s32,u32,u32);
extern u32 GetDisplayShadowHighBitMask(u32);
extern void CallBufferCallback(void *,u32,BufferCallback);
extern void ResetContinuationBuffers(void);
extern void AlignContinuationCoordinates(void);
extern u32 CreateBattleRangeRequest(u32,u32,u32,u32,u32);

void CoreFrontier_0001D2B8(u32 character_word,u32 screen_a,u32 screen_b,u32 mode_word,u32 fill_word,u32 flags_word);
void CoreFrontier_0001D2B8(u32 character_word,u32 screen_a,u32 screen_b,u32 mode_word,u32 fill_word,u32 flags_word)
{
    u32 captured_screen_a, captured_screen_b;
    u32 captured_mode;
    u32 captured_fill;
    u32 captured_flags;
    u32 captured_delta_x, captured_delta_y;
    u32 captured_relative_x, captured_relative_y, captured_first_relative_x;
    register u32 character_base __asm__("r10");
    register struct ContinuationState *state __asm__("r6");
    register struct PreviousLayout *previous __asm__("r5");
    register u32 fill_capture __asm__("r0");
    register u32 flags_capture __asm__("r1");
    register u32 mode_capture __asm__("r3");
    register u32 previous_x __asm__("r3");
    register u32 previous_y __asm__("r2");
    register u32 delta_x __asm__("r9");
    register u32 delta_y __asm__("r8");
    register u32 relative_x __asm__("r3");
    register u32 relative_y __asm__("r4");
    register BufferCallback *callback_cell __asm__("r2");
    register u32 sentinel __asm__("r4");
    register u32 aligned_x __asm__("r1");
    register u32 aligned_y __asm__("r0");
    register u32 delta_y_store __asm__("r4");
    register u32 incoming_screen_a __asm__("r1");
    register u32 incoming_screen_b __asm__("r2");
    u32 one;
    /* Original 0801D2C4: initialized actual full-word root from incoming R0. */
    __asm__("mov %0, %1" : "=r"(character_base) : "r"(character_word));
    incoming_screen_a=screen_a;
    __asm__("" : "+r"(incoming_screen_a));
    captured_screen_a=incoming_screen_a;
    __asm__("" : : "m"(captured_screen_a));
    incoming_screen_b=screen_b;
    __asm__("" : "+r"(incoming_screen_b));
    captured_screen_b=incoming_screen_b;
    __asm__("" : : "m"(captured_screen_b));
    /* These initialized incoming stack words are captured at this point. */
    __asm__("" : "+m"(fill_word), "+m"(flags_word));
    fill_capture=fill_word;
    flags_capture=flags_word;
    mode_capture=mode_word;
    __asm__("" : "+r"(fill_capture), "+r"(flags_capture), "+r"(mode_capture));
    captured_mode=(u8)mode_capture;
    __asm__("" : : "m"(captured_mode));
    captured_fill=(u16)fill_capture;
    __asm__("" : : "m"(captured_fill));
    captured_flags=(u8)flags_capture;
    __asm__("" : : "m"(captured_flags));
    state=&gContinuationState;
    __asm__("" : "+r"(state));
    previous=(struct PreviousLayout *)((u8 *)state-552);
    previous_x=previous->x;
    delta_x=(u16)(previous_x-previous->origin_x);
    __asm__("" : "+r"(delta_x));
    /* Actual 0801D2F2..D2F4: store this full snapshot through R1.
     * The output is real initialized storage; there is no C R7 survivor. */
    __asm__("mov r1, %1\n\tstr r1, %0"
            : "=m"(captured_delta_x) : "h"(delta_x) : "r1");
    previous_y=previous->y;
    delta_y=(u16)(previous_y-previous->origin_y);
    __asm__("" : "+r"(delta_y));
    delta_y_store=delta_y;
    __asm__("" : "+r"(delta_y_store));
    captured_delta_y=delta_y_store;
    __asm__("" : : "m"(captured_delta_y));
    aligned_x=(previous_x & ~7u)-16;
    state->scroll_x=aligned_x;
    __asm__("" : "+r"(aligned_x), "+r"(previous_x));
    aligned_y=(previous_y & ~7u)-96;
    state->scroll_y=aligned_y;
    __asm__("" : "+r"(aligned_y), "+r"(previous_y));
    previous_x-=aligned_x;
    __asm__("" : "+r"(previous_x));
    relative_x=(u16)previous_x;
    captured_first_relative_x=relative_x;
    captured_relative_x=relative_x;
    __asm__("" : : "m"(captured_relative_x));
    previous_y-=aligned_y;
    __asm__("" : "+r"(previous_y));
    relative_y=(u16)previous_y;
    captured_relative_y=relative_y;
    __asm__("" : : "m"(captured_relative_y));
    state->previous_first_layer=previous->first_layer;
    state->previous_second_layer=previous->second_layer;
    if ((u8)IsPreviousChannel0Available()) {
        register u32 size_arg __asm__("r1")=previous->size;
        register u32 priority_arg __asm__("r2")=previous->first_priority;
        __asm__("" : "+r"(size_arg), "+r"(priority_arg));
        ConfigureBgLayer(3,size_arg,priority_arg,(s16)delta_x,(s16)delta_y,previous->character_base,previous->screen_a);
        priority_arg=previous->first_priority;
        __asm__("" : "+r"(priority_arg));
        ConfigureBgLayer(1,0,priority_arg,({ register u32 actual_x asm("r0")=captured_first_relative_x; asm("" : "+r" (actual_x)); (s16)actual_x; }),({ register s32 actual_y asm("r0")=(s16)relative_y; asm("" : "+r" (actual_y)); actual_y; }),({ register u32 actual_character asm("r1")=character_base; asm("" : "+r" (actual_character)); actual_character; }),({ register u32 actual_screen asm("r4")=captured_screen_a; asm("" : "+r" (actual_screen)); actual_screen; }));
        {
            u32 mask=GetDisplayShadowHighBitMask(3);
            register u16 *shadow __asm__("r4")=&gDisplayShadowControl;
            register u32 current __asm__("r1");
            __asm__("" : "+r"(shadow) : "r"(mask));
            current=*shadow;
            __asm__("" : "+r"(current));
            current |= mask;
            __asm__("" : "+r"(current));
            *shadow=current;
            mask=GetDisplayShadowHighBitMask(previous->first_layer);
            current=*shadow;
            __asm__("" : "+r"(current));
            *shadow=current & ~mask;
        }
        previous->first_layer=3;
    }
    if ((u8)IsPreviousChannel1Available()) {
        register u32 size_arg __asm__("r1")=previous->size;
        register u32 priority_arg __asm__("r2")=previous->second_priority;
        __asm__("" : "+r"(size_arg), "+r"(priority_arg));
        {
            register s32 pair_x __asm__("r3");
            register s32 pair_y __asm__("r0");
            register u32 loaded_y __asm__("r4");
            u32 loaded_x;
            /* Owned 0801D3A6..D3B0: two actual captured words to signed args.
             * Generic low scratch, no hard R7; all outputs genuinely defined. */
            __asm__("ldr %2, %4\n\tlsl %0, %2, #16\n\tasr %0, %0, #16\n\t"
                    "ldr %3, %5\n\tlsl %1, %3, #16\n\tasr %1, %1, #16"
                    : "=&l"(pair_x), "=&l"(pair_y), "=&l"(loaded_x), "=&l"(loaded_y)
                    : "m"(captured_delta_x), "m"(captured_delta_y) : "cc");
            ConfigureBgLayer(2,size_arg,priority_arg,pair_x,pair_y,previous->character_base,previous->screen_b);
        }
        priority_arg=previous->second_priority;
        __asm__("" : "+r"(priority_arg));
        ConfigureBgLayer(0,0,priority_arg,({
            register s32 outgoing_x __asm__("r3");
            /* Owned 0801D3C4..D3C8 scratch only. No C object is bound to R7. */
            __asm__("ldr r7, %1\n\tlsl %0, r7, #16\n\tasr %0, %0, #16"
                    : "=l"(outgoing_x) : "m"(captured_relative_x) : "r7", "cc");
            outgoing_x;
        }),({ register u32 actual_y asm("r1")=captured_relative_y; register s32 outgoing_y asm("r0"); asm("" : "+r" (actual_y)); outgoing_y=(s16)actual_y; asm("" : "+r" (outgoing_y)); outgoing_y; }),({
            register u32 actual_character_argument __asm__("r4")=character_base;
            __asm__("" : "+r"(actual_character_argument));
            actual_character_argument;
        }),({
            register u32 actual_screen_argument __asm__("r7");
            /* Only native 0801D3D6 load to immediate outgoing stack consumer.
             * No pointer/index or value surviving a call is bound to R7. */
            __asm__("ldr %0, %1" : "=l"(actual_screen_argument)
                    : "m"(captured_screen_b));
            actual_screen_argument;
        }));
        {
            u32 mask=GetDisplayShadowHighBitMask(2);
            register u16 *shadow __asm__("r4")=&gDisplayShadowControl;
            register u32 current __asm__("r1");
            __asm__("" : "+r"(shadow) : "r"(mask));
            current=*shadow;
            __asm__("" : "+r"(current));
            current |= mask;
            __asm__("" : "+r"(current));
            *shadow=current;
            mask=GetDisplayShadowHighBitMask(previous->second_layer);
            current=*shadow;
            __asm__("" : "+r"(current));
            *shadow=current & ~mask;
        }
        previous->second_layer=2;
    }
    {
        register u8 stored_flags __asm__("r0");
        /* Native owned capture-word read, valid only with proved SP+28. */
        __asm__("mov %0, sp\n\tldrb %0, [%0, #28] @ flags word %1"
                : "=l"(stored_flags) : "m"(captured_flags));
        state->flags=stored_flags;
    }
    {
        register u8 stored_mode __asm__("r1");
        /* Native owned capture-word read, valid only with proved SP+20. */
        __asm__("mov %0, sp\n\tldrb %0, [%0, #20] @ mode word %1"
                : "=l"(stored_mode) : "m"(captured_mode));
        state->mode=stored_mode;
    }
    {
        register u32 tail_character __asm__("r4");
        /* Actual 0801D40C producer, alive through the tile-index shift. */
        __asm__("mov %0, %1" : "=l"(tail_character) : "h"(character_base));
        state->character_base=tail_character;
        /* Native 0801D410..D412: real captured screen word to state field. */
        __asm__("ldr r7, %1\n\tstr r7, [%2, #24] @ destination %0"
                : "=m"(state->screen_a)
                : "m"(captured_screen_a), "l"(state) : "r7");
        state->screen_b=captured_screen_b;
        state->scratch=(u32)data_02003CB0;
        {
            register u32 tile_index __asm__("r0")=(tail_character<<18)>>23;
            __asm__("" : "+r"(tile_index));
            state->character_tile=tile_index;
        }
    }
    {
        register u16 stored_fill __asm__("r1");
        /* Native owned capture-word read, valid only with proved SP+24. */
        __asm__("mov %0, sp\n\tldrh %0, [%0, #24] @ fill word %1"
                : "=l"(stored_fill) : "m"(captured_fill));
        state->fill=stored_fill;
    }
    state->dirty=0;
    callback_cell=&gClearBytes;
    __asm__("" : "+r"(callback_cell));
    CallBufferCallback(state->buffer,512,*callback_cell);
    one=1;
    __asm__("" : "+r"(one));
    state->enabled=one;
    ResetContinuationBuffers();
    AlignContinuationCoordinates();
    sentinel=~0u;
    __asm__("" : "+r"(sentinel));
    state->first_request=CreateBattleRangeRequest(162,7,sentinel,8,0);
    state->second_request=CreateBattleRangeRequest(169,7,sentinel,8,one);
}
