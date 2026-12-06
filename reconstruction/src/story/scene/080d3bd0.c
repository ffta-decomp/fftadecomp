typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef struct SequenceRamp {
    u16 value;
    s16 remaining;
    s16 error;
    u16 step;
    u16 period;
    u16 magnitude;
} SequenceRamp;

typedef struct SequenceContext {
    const u8 *definition;
    u8 flags;
    u8 channelMode;
    u8 unknown06[2];
    u8 currentA, currentB;
    u8 unknown0A[2];
    u16 index;
    u16 holdA, holdB;
    u16 unknown12;
    SequenceRamp rampA, rampB;
} SequenceContext;

extern void InitializeSequenceRamp(SequenceRamp *, s32, s32, s32);
extern volatile u8 sequenceDisplayShadow[];

static inline unsigned int ReadSequenceWord(const u8 *data)
{
    u16 low = data[0];
    register unsigned int high __asm__("r0") = data[1];

    __asm__("" : "+l"(high) : "l"(low));
    high = (high << 8) | low;
    __asm__("" : "+l"(high));
    return high;
}

static inline s16 ReadSequenceCallDuration(const u8 *data)
{
    register unsigned int low __asm__("r4") = data[0];
    register unsigned int high __asm__("r3") = data[1];

    __asm__("" : "+l"(high), "+l"(low));
    high = (high << 8) | low;
    return (s16)high;
}

void LoadNextSequenceTransition(SequenceContext *context)
    __asm__("RemainingBand43_000D3BD0");
void LoadNextSequenceTransition(SequenceContext *context)
{
    const u8 *definition = context->definition;
    const u8 *entry;
    unsigned int sentinel = 0xFFFFu;

    __asm__("" : "+l"(sentinel));
next_entry:
    {
        register unsigned int resetIndex __asm__("r4");
        register unsigned int nextIndex __asm__("r0");
        register unsigned int countHigh __asm__("r1");
        register unsigned int countLow __asm__("r2");
        u8 a;

        entry = definition + 6 + 4 * context->index;
        if (ReadSequenceWord(entry) != sentinel)
            goto transition;
        a = entry[2];
        resetIndex = 0;
        __asm__("" : "+l"(resetIndex) : "l"(a));
        context->currentA = a;
        context->currentB = entry[3];
        nextIndex = context->index + 1u;
        __asm__("" : "+l"(nextIndex));
        context->index = nextIndex;
        countLow = definition[4];
        countHigh = definition[5] << 8;
        __asm__("" : "+l"(nextIndex), "+l"(countHigh), "+l"(countLow));
        nextIndex = (u16)nextIndex;
        __asm__("" : "+l"(nextIndex), "+l"(countHigh), "+l"(countLow));
        countHigh |= countLow;
        __asm__("" : "+l"(countHigh));
        if (nextIndex >= countHigh && (context->flags & 1))
            context->index = resetIndex;
        goto next_entry;
    }

transition:
    context->holdA = 0;
    context->holdB = 0;
    if (entry[2] != context->currentA)
        InitializeSequenceRamp(&context->rampA, context->currentA, entry[2],
                               ReadSequenceCallDuration(entry));
    else
        context->holdA = ReadSequenceWord(entry);

    if (context->channelMode == 1 && entry[3] != context->currentB)
        InitializeSequenceRamp(&context->rampB, context->currentB, entry[3],
                               ReadSequenceCallDuration(entry));
    else
        context->holdB = ReadSequenceWord(entry);

    {
        register volatile u8 *lastDestination __asm__("r0");
        u8 lastValue;
        register u8 lastOldValue __asm__("r2");

        if (context->channelMode == 1) {
            volatile u8 *firstDestination;
            register u8 firstOldValue __asm__("r3");
            u8 a;

            lastDestination = sequenceDisplayShadow;
            __asm__("" : "+l"(lastDestination));
            a = context->currentA;
            firstDestination = lastDestination + 76;
            firstOldValue = *firstDestination;
            __asm__("" : : "l"(firstOldValue));
            *firstDestination = a;
            lastValue = context->currentB;
            lastDestination += 77;
        } else {
            lastDestination = sequenceDisplayShadow;
            __asm__("" : "+l"(lastDestination));
            lastValue = context->currentA;
            lastDestination += 78;
        }
        __asm__("" : "+l"(lastDestination));
        lastOldValue = *lastDestination;
        __asm__("" : : "l"(lastOldValue));
        *lastDestination = lastValue;
    }
}
