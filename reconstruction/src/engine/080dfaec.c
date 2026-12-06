typedef unsigned short u16;
extern u16 *RetailCall_08005bfc(void);
void RemainingBand43_000DFAEC(void)
{
    u16 *state = RetailCall_08005bfc();
    unsigned int flags = 0x7fff & state[3];
    flags &= 0xfffd;
    state[3] = flags;
}
