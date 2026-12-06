/* Swap the two four-word halves while IRQs are disabled, consume pending word. */
unsigned IsolatedCore57_ARM_00005088(void)
{
    unsigned *state = (unsigned *)0x030028a0;
    unsigned *block = state + 16;
    volatile unsigned char *ime = (volatile unsigned char *)0x04000208;
    unsigned a0, a1, a2, a3, b0, b1, b2, b3, pending;
    *ime = 0;
    a0 = block[0]; a1 = block[1]; a2 = block[2]; a3 = block[3];
    b0 = block[4]; b1 = block[5]; b2 = block[6]; b3 = block[7];
    block[0] = b0; block[1] = b1; block[2] = b2; block[3] = b3;
    block[4] = a0; block[5] = a1; block[6] = a2; block[7] = a3;
    pending = state[1];
    state[1] = 0;
    *ime = 1;
    return pending;
}
