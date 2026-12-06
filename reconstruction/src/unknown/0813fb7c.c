extern void RetailCall_0814186c(const void *source, void *destination, unsigned int control);

void CoreRegistered40_0013FB7C(void *destination, unsigned char pattern)
{
    unsigned short fill;
    unsigned int narrowed = (unsigned short)((pattern << 12) | (pattern << 8) |
                                             (pattern << 4) | pattern);
    /* Original explicitly normalizes the computed word before storing it. */
    asm("" : : "r" (narrowed));
    fill = narrowed;
    RetailCall_0814186c(&fill, destination, 0x01000010);
}
