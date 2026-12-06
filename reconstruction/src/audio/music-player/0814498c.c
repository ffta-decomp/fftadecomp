typedef unsigned char u8;
typedef unsigned int u32;
struct AudioPatternTrack {
    u8 unknown00[2];
    u8 depth;
    u8 unknown03[61];
    const u8 *cursor;
    const u8 *saved[3];
};
typedef char OriginalTrackSize[sizeof(struct AudioPatternTrack)==80?1:-1];
/* The two outgoing branches retain the incoming LR, SP and argument ABI.
 * All pattern-stack updates below are ordinary C. */
__attribute__((naked))
void AudioDispatchTailWrapper(void *incoming_context, struct AudioPatternTrack *incoming_track)
{
    register void *context asm("r0") = incoming_context;
    register struct AudioPatternTrack *track asm("r1") = incoming_track;
    register u32 index asm("r2") = track->depth;
    register u32 *indexed asm("r3");
    /* The fixed C frontend canonicalizes <3 into <=2. This four-byte
     * unsigned guard preserves the original MP2K comparison and carry edge.
     * On overflow it skips the C updates and reaches the finishing tail. */
    asm volatile("cmp %0, #3\n\tbcs .L_AudioPatternOverflow"
                 : : "r" (index) : "cc");
        index *= 4;
        asm("" : "+r" (index));
        indexed = (u32 *)((u8 *)track + index);
        asm("" : "+r" (indexed));
        indexed[17] = (u32)(track->cursor + 4);
        track->depth++;
    /* Both branches leave this frame permanently; each callee owns return. */
    asm volatile("b TailPatternJump\n.L_AudioPatternOverflow:\n\tb TailPatternFinish"
                 : : "r" (context), "r" (track) : "memory");
}
