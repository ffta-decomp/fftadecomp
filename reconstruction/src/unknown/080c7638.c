#define ADDRESS_020158B0 0x020158b0

typedef unsigned char u8;
typedef unsigned int u32;
extern u32 AdvanceSharedPhase(void *context, u8 mode);


/* Preserve the actual shared context, mode and low-byte polling result. */
u32 PollSharedPhaseModeZero(void)
{
    return (u8)AdvanceSharedPhase((void *)ADDRESS_020158B0, 0);
}
