extern unsigned char *RetailCall_08005bfc(void *owner);

void RemainingBand43_000D984C(void *owner, unsigned char alternate,
                              unsigned char first, unsigned char second)
{
    unsigned char *context = RetailCall_08005bfc(owner);
    register unsigned char *saved_context asm("r1") = context;
    unsigned char *pair;
    /* Original keeps the helper result in R1 before its two address arms. */
    asm("" : : "r" (saved_context));
    if (alternate == 0) {
        asm("" : "+r" (context));
        pair = context + 40;
    } else {
        asm("" : "+r" (saved_context));
        pair = saved_context + 42;
    }
    pair[0] = first;
    ++pair;
    asm("" : : "r" (pair));
    pair[0] = second;
}
