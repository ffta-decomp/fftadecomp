typedef signed short s16;
struct SignedPairSource {
    volatile unsigned int flags;
    unsigned char unknown04[20];
    s16 x;
    s16 y;
};

void CoreFrontier_00021D48(struct SignedPairSource *state, s16 *out_x, s16 *out_y)
{
    *out_x = state->x;
    *out_y = state->y;
    if (state->flags & 0x20) {
        int value = *out_x;
        asm("" : "+r" (value));
        *out_x = -value;
    }
    if (state->flags & 0x200) {
        int value = *out_x;
        asm("" : "+r" (value));
        *out_x = -value;
    }
    if (state->flags & 0x400) {
        int value = *out_x;
        asm("" : "+r" (value));
        *out_x = -value;
    }
}
