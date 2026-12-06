#include "ffta/types.h"

typedef struct AudioChannel AudioChannel;
typedef struct {
    u8 reserved_00[32];
    AudioChannel *first;
} AudioChannelList;

struct AudioChannel {
    u8 reserved_00[44];
    AudioChannelList *owner;
    AudioChannel *previous;
    AudioChannel *next;
};

__attribute__((naked))
AudioChannel *UnlinkAudioChannel(AudioChannel *input)
{
    register AudioChannel *channel asm ("r0") = input;
    AudioChannelList *owner;

    asm ("" : "+r" (channel));
    owner = channel->owner;

    if (owner) {
        AudioChannel *next = channel->next;
        AudioChannel *previous = channel->previous;

        if (previous)
            previous->next = next;
        else
            owner->first = next;
        if (next)
            next->previous = previous;
        asm ("" : "+r" (channel));
        channel->owner = 0;
    }
    asm ("" : "+r" (channel));
    /* Original stackless leaf return; C owns all 30B of unlink operations. */
    asm volatile ("bx lr" : : "r" (channel) : "memory");
    return channel;
}
