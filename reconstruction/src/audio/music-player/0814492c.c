typedef unsigned char u8;
typedef unsigned int u32;

extern const u32 AudioDispatchSourceWords[] __asm__("data_0836D098");

/* One original multi-entry audio unit. The explicit islands own its IP/LR
 * convention and its flag-consuming branches. The pinned Thumb backend emits
 * CMP for C tests instead of reusing the preceding SUBS/LSRS flags. None of
 * these islands is pure C. Loads, stores and pointer advances remain C. */
__attribute__((naked)) void AudioDispatchCopyAndReadHelpers(u32 *output)
{
    register u32 *destination asm("r0") = output;
    register int count asm("r1");
    register const u32 *source asm("r2");
    register u32 value asm("r3");

    asm volatile("mov ip, lr");
    count = 36;
    source = AudioDispatchSourceWords;
    asm volatile(".Laudio_copy_word:"
                 : "+r"(source), "+r"(count) : "r"(destination));
    value = *source;
    asm volatile("bl .L_AudioGuardWord" : "+r"(value)
                 : "r"(source), "r"(destination), "r"(count) : "lr");
    *destination++ = value;
    ++source;
    /* This back edge retains the original SUBS flags. The next entry uses
     * the live source register supplied by its caller, not a C continuation. */
    asm volatile("sub r1, #1\n\tbgt .Laudio_copy_word\n\tbx ip\n\t.short 0\n\t.thumb_func\n.L_AudioReadByte:"
                 : "+r"(count), "+r"(source), "+r"(destination) : : "cc");
    value = *(const u8 *)source;
    /* R3 is the custom result; R0/R1/R2/IP are preserved. Branches here test
     * address>>25, unsigned address<source, and address>>14 in original order.
     * Only the invalid-address fallthrough reaches the C zero assignment. */
    asm volatile(".thumb_func\n.L_AudioGuardWord:\n\tpush {r0}\n\tlsr r0, r2, #25\n\tbne .Laudio_guard_return\n\tldr r0, .L_AudioSourceLiteral\n\tcmp r2, r0\n\tbcc .Laudio_guard_zero\n\tlsr r0, r2, #14\n\tbeq .Laudio_guard_return\n.Laudio_guard_zero:"
                 : : "r"(source), "r"(value) : "r0", "cc");
    value = 0;
    asm volatile(".Laudio_guard_return:\n\tpop {r0}\n\tbx lr\n\t.balign 4, 0\n.L_AudioSourceLiteral:"
                 : : "r"(value) : "r0");
    /* The compiler's sole source-address pool word follows this label. */
}

struct ByteCursor {
    u8 known_prefix[64];
    const u8 *current;
};

__attribute__((naked)) void AudioNextAndAdvanceByte(u32 saved_r0,
    struct ByteCursor *cursor)
{
    register struct ByteCursor *state asm("r1") = cursor;
    register const u8 *address asm("r2") = state->current;
    register u32 value asm("r3");
    /* The second entry inherits the actual R2 cursor and bypasses its load. */
    asm volatile(".thumb_func\n.L_AudioAdvanceByte:"
                 : "+r"(address) : "r"(state));
    value = (u32)(address + 1);
    asm("" : "+r"(value) : "r"(address), "r"(state));
    state->current = (const u8 *)value;
    value = *address;
    asm volatile("b .L_AudioGuardWord" : : "r"(value), "r"(address));
}
