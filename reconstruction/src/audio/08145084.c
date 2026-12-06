/* ASM-derived audio dispatch prefix. Special helper ABI is declared at each
 * instruction island; the ordinary C logic owns the parameter store and test. */
typedef unsigned char u8;
struct AudioTrackCommandState {
    u8 prefix00[22];
    u8 field_16, field_17, mode_18, field_19, field_1A;
    u8 prefix27[37];
    const u8 *command;
};
typedef char TrackStreamOffset[(sizeof(struct AudioTrackCommandState) == 68) ? 1 : -1];
/* Link symbols only: custom incoming R1 / returned R3, not C-callable APIs. */
extern void func_08145064(void);
extern void func_08145048(void);
void *StoreRawAudioTrackField17(void *incoming_context,
                                struct AudioTrackCommandState *incoming_track)
    __asm__("CoreLibrary42_00145084");

__attribute__((naked))
void *StoreRawAudioTrackField17(void *incoming_context,
                              struct AudioTrackCommandState *incoming_track)
{
    register void *context __asm__("r0") = incoming_context;
    register struct AudioTrackCommandState *track __asm__("r1") = incoming_track;
    register u8 *return_address __asm__("ip");
    register unsigned int value __asm__("r3");
    /* Real inherited LR is saved by a real instruction, not empty output asm. */
    __asm__ __volatile__("mov %0, lr" : "=r" (return_address));
    /* Fetch from track->command, advance stream, return fetched byte in R3.
     * The original helper leaves R0/R1/IP untouched. */
    __asm__ __volatile__("bl func_08145064"
        : "=r" (value), "+r" (track) : : "r2", "lr", "cc", "memory");
    track->field_17 = value;
    if (value == 0) {
        /* Native helper clears fields +0x16/+0x1A and updates flags,
         * preserving R0/R1/IP. */
        __asm__ __volatile__("bl func_08145048"
            : "+r" (track) : : "r2", "r3", "lr", "cc", "memory");
    }
    __asm__ __volatile__("bx %0" : : "r" (return_address),
                        "r" (context), "r" (track) : "memory");
    return context;
}
