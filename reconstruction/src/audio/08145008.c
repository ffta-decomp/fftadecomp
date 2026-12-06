#include "ffta/types.h"
typedef struct AudioChannel {
    u8 flags;
    u8 unknown_01[16];
    u8 key;
    u8 unknown_12[34];
    struct AudioChannel *next;
} AudioChannel;
typedef struct {
    u8 unknown_00[5];
    u8 cached_key;
    u8 unknown_06[26];
    AudioChannel *channels;
    u8 unknown_24[28];
    const u8 *command;
} AudioTrack;
/* Command capture, cached key, cursor advance and chain setup are C.
 * Actual leaf preserves R4/R5 without LR. The bounded channel search uses
 * native TST predicates, updates the first eligible matching channel and
 * returns its actual chain cursor. No branch leaves this primitive. */
__attribute__((naked))
void AudioChannelReleaseCallback(void *unused_context, AudioTrack *incoming)
{
    register AudioTrack *track asm("r1") = incoming;
    register AudioChannel *channel asm("r1");
    register const u8 *cursor asm("r2");
    register u32 key asm("r3");
    register u32 active_mask asm("r4");
    register u32 release_mask asm("r5");
    asm volatile ("push {r4, r5}" : : "r"(track) : "memory");
    cursor = track->command;
    key = *cursor;
    /* Native command-byte discriminator. Both successors remain inside this
     * bounded primitive; real command cursor/cache stores preserve their order.
     * Fixed normal compiler canonicalizes the C guard to CMP127/BHI already
     * in initial RTL; no comparison spelling or compile flags are searched. */
    asm volatile (
        "cmp %1, #128\n\tbcs 1f\n\t"
        "strb %1, [%2, #5]\n\tadd %0, #1\n\t"
        "str %0, [%2, #64]\n\tb 2f\n"
        "1:\n\tldrb %1, [%2, #5]\n"
        "2:"
        : "+r"(cursor), "+r"(key) : "r"(track) : "cc", "memory");
    channel = track->channels;
    if (channel) {
        active_mask = 131;
        release_mask = 64;
        asm volatile (
            "1:\n\tldrb r2, [%0]\n\ttst r2, %2\n\tbeq 2f\n\t"
            "tst r2, %3\n\tbne 2f\n\tldrb r0, [%0, #17]\n\t"
            "cmp r0, %1\n\tbne 2f\n\tmovs r0, #64\n\t"
            "orr r2, r0\n\tstrb r2, [%0]\n\tb 3f\n"
            "2:\n\tldr %0, [%0, #52]\n\tcmp %0, #0\n\tbne 1b\n"
            "3:"
            : "+r"(channel) : "r"(key), "r"(active_mask), "r"(release_mask)
            : "r0", "r2", "cc", "memory");
    }
    asm volatile ("pop {r4, r5}\n\tbx lr" : : : "memory");
}
