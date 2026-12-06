typedef unsigned short u16;

#define DISPLAY_STATUS ((volatile u16 *)0x04000004)

/* Wait for the next rising edge of the display status VBlank flag. */
#define WAIT_FOR_VBLANK_EDGE(register_pointer) do { \
    u16 status = *(register_pointer);                \
    if (status & 1) {                                \
        do { status = *(register_pointer); }         \
        while (status & 1);                          \
    }                                               \
    do { status = *(register_pointer); }             \
    while (!(status & 1));                           \
} while (0)

#if defined(SINGLE_VBLANK_EDGE)
void WaitForNextVBlank(void)
{
    WAIT_FOR_VBLANK_EDGE(DISPLAY_STATUS);
}
#elif defined(MULTIPLE_VBLANK_EDGES)
void WaitForVBlankEdges(u16 count)
{
    u16 completed = 0;
    while (completed < count) {
        WAIT_FOR_VBLANK_EDGE(DISPLAY_STATUS);
        ++completed;
    }
}
#else
#error Select one VBlank wait function
#endif
