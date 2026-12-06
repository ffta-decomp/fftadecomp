typedef unsigned char c08_u8;
typedef unsigned short c08_u16;
typedef unsigned int c08_u32;

extern c08_u32 JumpToRomEntry(c08_u32 body_entry, volatile c08_u8 *root,
                              c08_u16 incoming_descriptor_halfword);

#define BATTLE_CONTINUATION_BODY_THUMB_ENTRY 0x08a3a311u
#define PUBLIC_ENTRY_FRAME_DELTA 4u

c08_u32 BattleCallbackProducer_000A5B98(volatile c08_u8 *root)
{
    c08_u32 current_stack_pointer;
    c08_u16 incoming_descriptor_halfword;
    c08_u32 entry_stack_delta = 34u - PUBLIC_ENTRY_FRAME_DELTA;

    __asm__ volatile("mov %0, sp" : "=r"(current_stack_pointer) : : "memory");
    incoming_descriptor_halfword = *(volatile c08_u16 *)(
        current_stack_pointer - entry_stack_delta);
    return JumpToRomEntry(BATTLE_CONTINUATION_BODY_THUMB_ENTRY, root,
                          incoming_descriptor_halfword);
}
