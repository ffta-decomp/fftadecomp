struct AudioCursorState {
    unsigned char unknown00[2];
    unsigned char count;
    unsigned char unknown03[61];
    unsigned int current;
    unsigned int saved[1];
};

__attribute__((naked))
void *CoreLibrary42_001449A8(void *context, struct AudioCursorState *incoming_state)
{
    register void *preserved_context asm("r0") = context;
    register struct AudioCursorState *state asm("r1") = incoming_state;
    register unsigned int count asm("r2") = state->count;
    register struct AudioCursorState *indexed asm("r3");
    if (count != 0) {
        count--;
        state->count = count;
        count *= 4;
        asm("" : "+r" (count));
        indexed = (struct AudioCursorState *)((char *)state + count);
        asm("" : "+r" (indexed));
        state->current = indexed->saved[0];
    }
    asm("" : "+r" (preserved_context), "+r" (state));
    /* Native stackless dispatch ABI: return directly through unchanged LR. */
    asm volatile ("bx lr" : : "r" (preserved_context), "r" (state) : "memory");
    return preserved_context;
}
