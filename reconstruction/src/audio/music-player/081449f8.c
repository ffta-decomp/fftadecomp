typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
/* Original audio ABI and field widths. STRH truncates storage only: the
 * doubled R3 working word survives into the wrapping multiply and LSR8. */
enum { PLAYER_TEMPO_BASE_HALFWORD = 14, PLAYER_TEMPO_SCALE_HALFWORD = 15,
       PLAYER_EFFECTIVE_TEMPO_HALFWORD = 16 };

/* Native dispatcher entry; retain R0/R1/R3 and inherited IP/LR ABI. */
void SetMusicPlayerTempoCommand(u16 *output, u8 *state,
                                                u32 old_cursor, u32 incoming)
    __asm__("CoreLibrary42_001449F8");

__attribute__((naked)) void SetMusicPlayerTempoCommand(u16 *output, u8 *state,
                                                u32 old_cursor, u32 incoming)
{
    register u16 *context asm("r0") = output;
    register u8 *cursor_state asm("r1") = state;
    register u32 value asm("r3") = incoming;
    register u32 factor asm("r2");
    asm volatile("mov ip, lr");
    asm volatile("bl RetailCall_08144960" : "+r"(value)
                 : "r"(context), "r"(cursor_state)
                 : "r2", "lr", "cc", "memory");
    value <<= 1;
    asm("" : "+r"(value) : "r"(context));
    context[PLAYER_TEMPO_BASE_HALFWORD] = value;
    factor = context[PLAYER_TEMPO_SCALE_HALFWORD];
    asm("" : "+r"(factor) : "r"(context), "r"(value));
    value *= factor;
    value >>= 8;
    context[PLAYER_EFFECTIVE_TEMPO_HALFWORD] = value;
    asm volatile("bx ip");
}
