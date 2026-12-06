typedef unsigned char u8;
typedef unsigned int u32;
/* Original custom audio boundary, then byte storage and a fresh flags read.
 * The mask is defined after that load; no caller-visible reads are cached. */
enum { TRACK_FLAGS_BYTE = 0, TRACK_PITCH_BEND_BYTE = 14,
       TRACK_PITCH_CHANGED_FLAGS = 12, AUDIO_COMMAND_CENTER = 64 };

/* Native dispatcher entry; retain R0/R1/R3 and inherited IP/LR ABI. */
void SetAudioTrackPitchBendCommand(u32 saved_r0, u8 *state,
                                                u32 old_cursor, u32 incoming)
    __asm__("CoreLibrary42_00144A78");

__attribute__((naked)) void SetAudioTrackPitchBendCommand(u32 saved_r0, u8 *state,
                                                u32 old_cursor, u32 incoming)
{
    register u8 *context asm("r1") = state;
    register u32 value asm("r3") = incoming;
    register u32 mask asm("r2");
    asm volatile("mov ip, lr");
    asm volatile("bl RetailCall_08144960" : "+r"(value)
                 : "r"(context) : "r2", "lr", "cc", "memory");
    value -= AUDIO_COMMAND_CENTER;
    context[TRACK_PITCH_BEND_BYTE] = value;
    value = context[TRACK_FLAGS_BYTE];
    asm("" : "+r"(value) : "r"(context));
    mask = TRACK_PITCH_CHANGED_FLAGS;
    asm("" : "+r"(mask) : "r"(context), "r"(value));
    value |= mask;
    context[TRACK_FLAGS_BYTE] = value;
    asm volatile("bx ip");
}
