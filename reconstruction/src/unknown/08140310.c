#define ADDRESS_03003A60 0x03003a60
#define ADDRESS_08998C60 0x08998c60
#define ADDRESS_08998900 0x08998900
#define ADDRESS_0897D078 0x0897d078
#define ADDRESS_089A5658 0x089a5658
#define ADDRESS_089A55B8 0x089a55b8
#define ADDRESS_03000940 0x03000940
#define ADDRESS_089951A0 0x089951a0
#define ADDRESS_0899F31C 0x0899f31c
#define ADDRESS_0899FB1C 0x0899fb1c
#define ADDRESS_03003860 0x03003860
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct SceneStreamState {
    u16 number;
    u16 depth;
} SceneStreamState;

typedef struct SceneGraphicsStream {
    const void *streamTiles;
    const void *streamIndex;
    u8 unknown08[12];
    void *overlay;
    const void *streamCursor;
    u8 unknown28;
    u8 streamedTiles;
    u8 unknown30[14];
    u8 tileTransfer[28];
    u8 mapTransferA[28];
    u8 mapTransferB[28];
    u8 mapTransferC[28];
    u8 savedPalette[512];
    s8 restoredStrips;
    u8 unknown669[3];
    void *fade;
    s16 waitFrames;
    u8 unknown678[2];
    SceneStreamState returnState;
    u16 returnStates[0];
} SceneGraphicsStream;

enum {
    LOAD_GRAPHICS,
    LOAD_MAPS,
    WAIT_TO_FADE,
    RESTORE_PALETTE,
    FINISHED
};

#define WORD_AT(address) (*(const u32 *)(address))

extern const u32 ScenePaletteFillSlot;
extern const u32 ScenePaletteCopySlot;
extern const u32 ScenePrimaryMapTargets[6];
extern const u32 SceneSecondaryMapTargets[6];

extern void RetailCall_08142250(void *dest, u32 amountOrSource,
                                u32 valueOrSize, u32 callback);
extern void *RetailCall_08147d2c(u16 first, u16 count, u16 time,
                                const void *source);
extern void *RetailCall_08147ad0(u16 first, u16 count, u16 time);
extern int RetailCall_081485d4(void *fade);
extern void RetailCall_081484cc(void *fade);
extern void RetailCall_08000a98(void *transfer, const void *source,
                                u32 dest, u16 size);
extern void RetailCall_080a946c(SceneGraphicsStream *stream);
extern void RetailCall_08001f34(void *overlay, int x, int y, int mode,
                                int a, int b, int c, int d, int e, int f, int g);

int CoreLibrary42_00140310(SceneGraphicsStream *stream, u8 skip)
{
    void *overlay;

    switch (stream->returnState.number) {
    case LOAD_GRAPHICS: {
        register const u32 *callbackSlot asm("r6") = &ScenePaletteFillSlot;
        u8 *palette = (u8 *)ADDRESS_03003A60;
        register u32 paletteSize asm("r5") = sizeof(stream->savedPalette);
        const u8 *initialPalette;
        const u8 *index;
        volatile u8 *display;
        int remaining;
        int paletteDelta;
        u32 callback;
        void *savedPalette;
        u16 *savedStates;
        SceneStreamState *state;
        u16 depth;
        u32 savedStateOffset;
        u16 *savedState;

        asm("" : "+r"(callbackSlot));
        asm("" : "+r"(paletteSize));
        callback = *callbackSlot;
        RetailCall_08142250(palette, paletteSize, 255, callback);
        paletteDelta = -(int)sizeof(stream->savedPalette);
        palette += paletteDelta;
        callback = *callbackSlot;
        RetailCall_08142250(palette, paletteSize, 255, callback);
        callbackSlot = &ScenePaletteCopySlot;
        asm("" : "+r"(callbackSlot));
        initialPalette = (const u8 *)ADDRESS_08998C60;
        callback = *callbackSlot;
        RetailCall_08142250(palette, (u32)initialPalette, paletteSize, callback);
        savedPalette = stream->savedPalette;
        callback = *callbackSlot;
        RetailCall_08142250(savedPalette, (u32)initialPalette, paletteSize, callback);
        stream->fade = RetailCall_08147d2c(256, 256, 16, (const void *)ADDRESS_08998900);
        RetailCall_08000a98(stream->tileTransfer, (const void *)ADDRESS_0897D078,
                            0x06010000, 16384);
        stream->streamedTiles = 1;
        stream->streamTiles = (const void *)ADDRESS_089A5658;
        index = (const u8 *)ADDRESS_089A55B8;
        stream->streamIndex = index;
        stream->streamCursor = index + *(const u32 *)index;

        savedStates = stream->returnStates;
        for (remaining = 31; remaining >= 0; --remaining)
            RetailCall_080a946c(stream);

        display = (volatile u8 *)ADDRESS_03000940;
        (void)display[74];
        display[74] = 72;
        (void)display[75];
        display[75] = 52;
        (void)display[76];
        display[76] = 8;
        (void)display[77];
        display[77] = 8;

        state = &stream->returnState;
        state->number = WAIT_TO_FADE;
        depth = state->depth++;
        savedStateOffset = (u32)depth * sizeof(*savedStates);
        savedState = (u16 *)((u32)savedStates + savedStateOffset);
        *savedState = WAIT_TO_FADE;
        state->number = LOAD_MAPS;
        break;
    }
    case LOAD_MAPS: {
        void *transfer;
        const void *map;
        const u32 *targets;
        SceneStreamState *state;
        int depth;

        transfer = stream->mapTransferA;
        map = (const void *)ADDRESS_089951A0;
        targets = ScenePrimaryMapTargets;
        RetailCall_08000a98(transfer, map, targets[4], 0x16f0);
        RetailCall_08000a98(stream->mapTransferB, (const void *)ADDRESS_0899F31C,
                            targets[5], 1024);
        RetailCall_08000a98(stream->mapTransferC, (const void *)ADDRESS_0899FB1C,
                            SceneSecondaryMapTargets[5], 1024);
        state = &stream->returnState;
        depth = state->depth - 1;
        state->depth = depth;
        state->number = stream->returnStates[(u16)depth];
        break;
    }
    case WAIT_TO_FADE: {
        void *beforePump = stream->overlay;
        u16 frames;

        RetailCall_080a946c(stream);
        if (stream->fade && RetailCall_081485d4(stream->fade)) {
            RetailCall_081484cc(stream->fade);
            stream->fade = (void *)0;
        }
        if (skip && !stream->fade)
            stream->waitFrames = 96;

        frames = stream->waitFrames;
        if (stream->waitFrames <= 95) {
            stream->waitFrames = frames + 1;
        } else if (!stream->fade) {
            u16 paletteBank = 256;
            u16 duration = 48;
            if (skip)
                duration = 32;
            stream->fade = RetailCall_08147ad0(paletteBank, paletteBank, duration);
            stream->returnState.number = RESTORE_PALETTE;
        }

        if (!stream->streamedTiles || (skip && stream->waitFrames > 95)) {
            if (beforePump && !stream->overlay)
                stream->overlay = beforePump;
            stream->returnState.number = RESTORE_PALETTE;
        }
        goto draw_current_overlay;
    }
    case RESTORE_PALETTE: {
        void *beforePump = stream->overlay;
        register u32 counterOffset asm("r3");
        s8 *stripCounter;
        int strip;

        RetailCall_080a946c(stream);
        counterOffset = (u32)&((SceneGraphicsStream *)0)->restoredStrips;
        asm("" : "+r"(counterOffset));
        stripCounter = (s8 *)((u8 *)stream + counterOffset);
        strip = *stripCounter;
        if (strip <= 31 && (!skip || strip != 0)) {
            const u32 *slot = &ScenePaletteCopySlot;
            void *palette = (void *)ADDRESS_03003860;
            register u32 stripFieldOffset asm("r2") =
                (u32)&((SceneGraphicsStream *)0)->restoredStrips;
            register const s8 *stripField asm("r1");
            int offset;
            const u8 *source;
            u32 copy;

            asm("" : "+r"(stripFieldOffset));
            stripField = (const s8 *)((const u8 *)stream + stripFieldOffset);
            asm("" : "+r"(stripField));
            offset = (15 - (*stripField >> 1)) * 32;
            source = stream->savedPalette + offset;
            copy = *slot;
            RetailCall_08142250(palette, (u32)source, 32, copy);
            ++*stripCounter;
        }

        if (RetailCall_081485d4(stream->fade) && (skip || stream->restoredStrips > 31)) {
            RetailCall_081484cc(stream->fade);
            stream->returnState.number = FINISHED;
            break;
        }
        if (!stream->streamedTiles && beforePump) {
            overlay = stream->overlay;
            if (overlay)
                goto draw_overlay;
            stream->overlay = beforePump;
        }
draw_current_overlay:
        overlay = stream->overlay;
        if (!overlay)
            break;
draw_overlay:
        RetailCall_08001f34(overlay, 120, 112, 0, 0, 1, 0, 0, 0, 0, 0);
        break;
    }
    case FINISHED:
        return 0;
    }
    return 1;
}
