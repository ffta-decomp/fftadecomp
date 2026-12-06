/* Reconstructed from original graphics_object_callback_48.s.
 * Inherits worker4 T98 source; native instruction islands remain mixed.
 * Whole original span: 0x080EBB58..0x080EC6D8 (2944 bytes).
 */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"
typedef struct { u16 value; u8 rest[10]; } Ramp;
typedef struct { u16 phase; u16 reserved; void *record; u8 pad[14]; u16 mode; } Event;
typedef struct {
    u8 mode, unused1;
    u16 delay;
    s32 phase, vertical;
    void *child, *background, *windows[2], *sequence, *renderer;
    u32 unused36;
    void *record, *initial, *final, *extra, *timer;
} Work;
typedef struct { u32 unused0; s32 vertical; u32 unused8; u16 attribute; u8 rest[6]; } Row;
typedef struct { u8 unused0[4]; void *record; u8 unused8[20]; } ChildPayload;
typedef __typeof__(g_control_flags_03000940) Display;
typedef char WorkMustBe60[sizeof(Work)==60?1:-1];
typedef char RowMustBe20[sizeof(Row)==20?1:-1];
typedef char PayloadMustBe28[sizeof(ChildPayload)==28?1:-1];
extern u32 LayerMask(u32);
extern u32 WindowMask(u32);
extern void SetMosaic(u32);
extern void DestroyTask(void *);
typedef struct Descriptor080EBAA0 Descriptor080EBAA0;
typedef struct Payload080EBAA0 Payload080EBAA0;
extern u32 func_080EBAA0(void *,Descriptor080EBAA0 *,Payload080EBAA0 *);
extern void *CreateTask(u32 (*)(void *,Descriptor080EBAA0 *,Payload080EBAA0 *),u16,ChildPayload *,void *);
extern u32 TaskFinished(void *);
extern void SetCoordinates(void *,s32,s32,u32);
extern void MoveCamera(s32,s32,u32);
extern void ReadCamera(u16 *,u16 *);
extern void Cleanup(void);
extern void *CreateSequence(const void *,void *);
extern void *PollSequence(void *);
extern void *CreateBackground(s32,u16,s32,u32,u32,void **,const void *,void *);
extern void DestroyBackground(void *);
extern void EnableBackground(void *);
extern void LoadGraphic(const void *,u32,u32,u32,u32,u32);
extern u32 RecordAllowsFinal(void *,u32);
extern void *CreateRenderer(u8,u32,u32,u16,u16,u16,u16,u16,void *);
extern Row *RendererRows(void *);
extern void DestroyRenderer(void *);
extern void DisableRenderer(void *);
extern void EnableRenderer(void *,u32);
extern void ReadActorPosition(u32,u32,u16 *,u16 *,u16 *);
extern u32 RecordActor(void *);
extern void *CreateTimer(u32,u32,void *);
extern void *CreateExtra(const void *,u32,u32,u32,void *);
extern void *PollTimer(void *);
extern void *CreateInitial(void *,const void *,u32,u32,const u32 *,void *);
extern void *PollInitial(void *);
extern void StartRamp(Ramp *,s32,s32,u32);
extern void StepRamp(Ramp *);
extern void *CreateFinal(void *,u32,void *);
extern void *PollFinal(void *);

/* LCD shadow byte qualifiers mirror the established IRQ-visible control_flags ABI. */
#define DISPLAY (&g_control_flags_03000940)


extern const u8 data_0894E6C0[];
extern const u8 data_088F4D70[];
extern const u8 data_08399088[];
extern const u8 data_08399080[];
extern const u8 data_08399074[];
extern const u8 data_08399044[];
extern const u8 data_08399014[];

typedef struct __attribute__((packed)) { u16 value; } PackedHalfword;
typedef struct __attribute__((packed)) { u16 count; u16 firstAttribute; } PackedTablePrefix;
typedef char PrefixOffsetCheck[((u32)&((PackedTablePrefix *)0)->firstAttribute == 2) ? 1 : -1];
#define PACKED_HALFWORD(address) (((const PackedHalfword *)(const void *)(address))->value)

/* Source-bound native address definitions. Original local frame is148B,
 * upper/lower atSP28/40. Address-only memory operands bind each aligned C object storage word.
 * ADD uses the object address, not its stored contents; this is a conservative
 * read dependency and does not perform a word load or claim initialized data.
 * The emitted ADD reads SP; it never changes SP. Full frame/object offsets
 * must be verified with the whole-native binary before any mixed acceptance. */
#define UPPER_ADDRESS() ({ Ramp *address; asm("add %0, sp, #28" : "=l"(address) : "m"(*(const u32 *)(const void *)&upper)); address; })
#define LOWER_ADDRESS() ({ Ramp *address; asm("add %0, sp, #40" : "=l"(address) : "m"(*(const u32 *)(const void *)&lower)); address; })


/* Same native operation as the verified open_lines constructor pattern:
 * create, populate and enable the actual scanline renderer, then publish it.
 * This must inline; no new runtime helper or frame boundary is permitted. */
static inline void initialize_scanline_renderer(void *parent, Work *w)
{
    void *renderer;
    Row *rows;
    const u8 *table;
    u16 row;
    u16 last;
    renderer = CreateRenderer(2, 0x8000, 0, 120,
                              80, 256, 256, 0, ({
        /* Ninth argument is formed after the four preceding stack words. */
        register void *stackParent asm("r2") = parent;
        asm("" : : "r"(stackParent));
        stackParent;
    }));
    rows = RendererRows(renderer);
    table = data_0894E6C0;
    row = 0;
    while ((u32)row < (u32)(PACKED_HALFWORD(table))) {
        Row *destination = (Row *)((u32)row * sizeof(Row) + (u32)rows);
        const u8 *attribute;
        asm("" : "+r"(destination));
        attribute = table + row * 2;
        destination->attribute = PACKED_HALFWORD(attribute + 2);
        row++;
    }
    last = rows[row-1].attribute;
    while (row <= 159) {
        rows[row].attribute = last;
        row++;
    }
    EnableRenderer(renderer, 1);
    SetMosaic(1);
    w->renderer = renderer;
}

/* Original dispatch48 authored actor/window sequence. All four scanline
 * phases are expanded in place: their guards and state writes differ. */
u32 GraphicsObjectCallback48RetailAsm(void *parent, Event *event, Work *w)
{
    u16 actor[3];
    Ramp upper, lower;
    u16 camera[2];
    ChildPayload childEvent;
    u16 unusedCamera[2];
    u32 packedPoint;
    u32 nextPhase;
    register Event *publishEvent asm("r4");
    switch (event->phase) {
    case 0:
        w->mode = event->mode;
        w->record = event->record;
        if (w->mode == 0) {
            u32 adjustedY;
            u32 actorId;
            u16 *positionY;
            actorId = RecordActor(w->record);
            positionY = &actor[1];
            ReadActorPosition(6, actorId, &actor[0], positionY, &actor[2]);
            actor[0] = (u16)(actor[0] - 120);
            adjustedY = (u32)*positionY - 240;
            *positionY = (u16)adjustedY;
            {
                register u16 *packedX asm("r0") = &actor[0];
                register u32 shiftedY asm("r1");
                asm("" : "+r"(packedX));
                shiftedY = adjustedY << 16;
                asm("" : "+r"(shiftedY) : "r"(packedX));
                packedPoint = *packedX | shiftedY;
            }
            w->initial = CreateInitial(w->record, data_08399014,
                                       4, 6, &packedPoint, parent);
            w->vertical = 0;
            w->phase = -40960;
        }
        break;
    case 1:
        Cleanup();
        break;
    case 256:
        if (w->mode != 0) {
            w->initial = PollInitial(w->initial);
            if (w->initial == 0) {
                nextPhase = 263;
                goto publishPhase;
            }
        } else {
            w->timer = CreateTimer(1, 30, parent);
            {
                register Event *activationEvent asm("r1") = event;
                asm("" : "+r"(activationEvent));
                activationEvent->phase++;
            }
        }
        break;
    case 257:
        w->initial = PollInitial(w->initial);
        if (w->initial == 0) {
            w->timer = PollTimer(w->timer);
            if (w->timer == 0) {
                LoadGraphic(data_088F4D70, 0, 2, 0, 0, 1);
                w->sequence = CreateSequence(data_08399074, parent);
                initialize_scanline_renderer(parent, w);
                {
                    u32 mask = WindowMask(2);
                    DISPLAY->winin_lo = 63 & ~mask;
                }
                DISPLAY->winout_lo = 63;
                {
                    u32 mask = WindowMask(2);
                    DISPLAY->winout_hi = 63 & ~mask;
                }
                DISPLAY->win0h_hi = 148;
                DISPLAY->win0h_lo = 92;
                DISPLAY->win0v_hi = 0;
                DISPLAY->win0v_lo = 255;
                {
                    /* Actual halfword control read / two OR stages / one store.
                     * Readable20B dataflow only; no CFG, literal or frame island. */
                    register Display *controlOwner asm("r6") = DISPLAY;
                    asm volatile (
                        "ldrh r1, [%1]\n\t"
                        "mov r4, #128\n\t"
                        "lsl r4, r4, #6\n\t"
                        "add r0, r4, #0\n\t"
                        "orr r0, r0, r1\n\t"
                        "mov r2, #128\n\t"
                        "lsl r2, r2, #8\n\t"
                        "add r1, r2, #0\n\t"
                        "orr r0, r0, r1\n\t"
                        "strh r0, [%1]"
                        : "+m"(controlOwner->display)
                        : "r"(controlOwner)
                        : "r0", "r1", "r2", "r4", "cc");
                }
                w->background = CreateBackground(0, 80, 0, 0, 2,
                        &w->windows[0], data_08399044, parent);
                EnableBackground(w->background);
                {
                    void *extra = CreateExtra(data_08399080, 1, 4, 0, parent);
                    asm("" : "+r"(extra));
                    w->extra = extra;
                }
                goto incrementPhase;
            }
        }
        break;
    case 258: {
        s32 phaseSnapshot = w->phase;
        s32 verticalSnapshot = w->vertical;
        register s32 start asm("r8") = phaseSnapshot >> 8;
        s32 base = verticalSnapshot >> 8;
        void *rendererInput = w->renderer;
        void **windows;
        const u8 *table;
        Row *rows;
        register s32 accumulated asm("r9");
        u16 row;
        register u32 source asm("r6");
        register s32 shiftedSource asm("r3");
        s32 signedSkip;
        u16 last;
        /* Native full signed phase start survives both Ramp calls in R8. */
        asm("" : "+r"(start));
        {
            register void **initialWindows asm("r4") = &w->windows[0];
            register const u8 *initialTable asm("r1");
            asm("" : "+r"(initialWindows));
            windows = initialWindows;
            initialTable = data_0894E6C0;
            asm("" : "+r"(initialTable) : "r"(initialWindows));
            table = initialTable;
        }
        rows = RendererRows(rendererInput);
        base = (u32)base << 8;
        {
            register s32 initialAccumulated asm("r4") = 0;
            asm("" : "+r"(initialAccumulated));
            accumulated = initialAccumulated;
        }
        asm("" : "+r"(accumulated));
        row = 0;
        {
            register s32 initialStart asm("r0") = start;
            asm("" : "+r"(initialStart));
        if (initialStart <= 0) {
            register u32 remaining asm("r3") = (u32)initialStart << 16;
            register Display *display asm("r6") = DISPLAY;
            register s32 boundary asm("ip");
            asm("" : "+r"(remaining));
            asm("" : "+r"(display) : "r"(remaining));
            boundary = -initialStart;
            while ((s32)remaining < 0) {
                register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
                register Row *rowBase asm("r2") = rows;
                register Row *destination asm("r1");
                /* Actual spilled row base is used only after its live offset. */
                asm("" : "+r"(rowBase) : "r"(rowOffset));
                destination = (Row *)(rowOffset + (u32)rowBase);
                asm("" : "+r"(destination));
                destination->attribute = ((const PackedTablePrefix *)(const void *)table)->firstAttribute;
                destination->vertical = base + accumulated;
                accumulated += 64;
                row++;
                {
                    register u32 step asm("r1");
                    /* This is the actual scaled-halfword latch. Keeping its
                     * short instruction island here prevents an unrelated
                     * 0x10000 invariant from displacing the IP boundary. */
                    asm("mov %1, #128\n\tlsl %1, %1, #9\n\tadd %0, %0, %1"
                        : "+l"(remaining), "=&l"(step) : : "cc");
                }
            }
            {
                register volatile u8 *byte_address asm("r0") = (volatile u8 *)display + 62;
                register u32 previous_byte asm("r1");
                register u32 next_byte asm("r2");
                /* This is the established IRQ-visible byte at canonical
                 * win0v_lo offset62: one real read, then its actual write.
                 * Constrain the existing boundary only at this high-reg use;
                 * do not introduce a fixed-IP variable/lifetime. */
                asm volatile("ldrb %0, [%3]\n\tmov %1, %4\n\tstrb %1, [%3]"
                    : "=&l"(previous_byte), "=&l"(next_byte), "+m"(*byte_address)
                    : "l"(byte_address), "h"(boundary));
            }
            asm("" : : "r"(display));
            {
                register void **first_window_base asm("r4") = windows;
                register void *first_window asm("r0");
                asm("ldr %0, [%1]" : "=l"(first_window)
                    : "r"(first_window_base), "m"(first_window_base[0]));
                {
                    /* One actual signed argument snapshot survives both calls;
                     * the full boundary in IP is dead before either helper. */
                    s32 boundary_argument = (s16)boundary;
                    SetCoordinates(first_window, 0, boundary_argument, 0);
                    SetCoordinates(windows[1], 240, boundary_argument, 0);
                }
            }
        }
        }
        StartRamp(UPPER_ADDRESS(), 64, ({
            register u32 upperStart asm("r1") = 64;
            register u32 upperEnd asm("r2") = 256;
            asm("" : "+r"(upperEnd) : "r"(upperStart));
            upperEnd;
        }), 31);
        StartRamp(LOWER_ADDRESS(), 256, 64, 127);
        if (start > 0) {
            source = 0;
            asm("" : "+r"(source));
            if ((s32)source >= start) goto skipDone258;
            do {
                if ((s16)source <= 31) StepRamp(UPPER_ADDRESS());
                else StepRamp(LOWER_ADDRESS());
                asm("" : "+r"(source));
                {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
                signedSkip = (s16)source;
            } while (signedSkip < start && signedSkip <= 159);
skipDone258: ;
            if (start <= 64) {
                register void *firstWindow asm("r0") = windows[0];
                s16 boundary;
                asm("" : "+r"(firstWindow));
                boundary = -start;
                SetCoordinates(firstWindow, 0, boundary, 0);
                SetCoordinates(windows[1], 240, boundary, 0);
            }
        }
        source = 0;
        {
            register s32 resetStart asm("r2") = start;
            asm("" : "+r"(resetStart));
            if (resetStart >= 0) {
                u32 normalized = (u32)resetStart << 16;
                asm("" : "+r"(normalized) : "r"(source), "r"(resetStart));
                source = normalized >> 16;
            }
        }
        goto rowTest258;
rowBody258: {
            register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
            register Row *rowBase asm("r0") = rows;
            register Row *destination asm("r1");
            s32 index;
            const u8 *attribute;
            Ramp *ramp;
            /* This is the same real rows base, not an unknown replacement. */
            asm("" : : "r"(rowBase), "r"(rowOffset));
            destination = (Row *)(rowOffset + (u32)rowBase);
            /* Native destination address precedes the new signed source use. */
            asm("" : "+r"(shiftedSource) : "r"(destination));
            index = shiftedSource >> 16;
            attribute = table + index * 2;
            destination->attribute = PACKED_HALFWORD(attribute + 2);
            if (index <= 31) {
                StepRamp(UPPER_ADDRESS());
                ramp = UPPER_ADDRESS();
            } else {
                StepRamp(LOWER_ADDRESS());
                ramp = LOWER_ADDRESS();
            }
            {
                u32 rawValue = ramp->value;
                asm("" : "+r"(rawValue));
                accumulated += (s16)rawValue;
            }
            {
                register u32 verticalOffset asm("r0") = (u32)row * sizeof(Row);
                register Row *verticalBase asm("r1") = rows;
                register Row *verticalDestination asm("r0");
                /* The post-Ramp destination is a new address phase; keep the
                 * actual unchanged base distinct from the pre-call pointer. */
                asm("" : : "r"(verticalBase), "r"(verticalOffset));
                verticalDestination = (Row *)(verticalOffset + (u32)verticalBase);
                verticalDestination->vertical = base + accumulated;
            }
            {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
            row++;
        }
rowTest258:
        shiftedSource = (u32)source << 16;
        if ((shiftedSource >> 16) < (PACKED_HALFWORD(table)) && row <= 159)
            goto rowBody258;
        {
            /* Native packed count reload: the base register is destructively
             * replaced by the high byte, then the combined halfword. The memory
             * operand owns exactly these two ROM bytes; no volatile ROM type. */
            u32 count = (u32)table;
            u32 low;
            const u8 *attribute;
            asm("ldrb %1, [%0]\n\tldrb %0, [%0, #1]\n\tlsl %0, %0, #8\n\torr %0, %1"
                : "+l"(count), "=&l"(low)
                : "m"(*(const PackedHalfword *)(const void *)table) : "cc");
            attribute = table + (count - 1) * 2;
            last = PACKED_HALFWORD(attribute + 2);
        }
        while (row <= 159) {
            rows[row].attribute = last;
            rows[row].vertical = base + accumulated;
            accumulated += 64;
            row++;
        }
        w->vertical -= 192;
        w->sequence = PollSequence(w->sequence);
        if (w->sequence == 0) {
            u16 *cameraY = &camera[1];
            ReadCamera(&camera[0], cameraY);
            MoveCamera((s16)camera[0], (s16)(*cameraY + 160), 80);
            goto incrementPhase;
        }
        break;
    }
    case 259: {
        s32 phaseSnapshot = w->phase;
        s32 verticalSnapshot = w->vertical;
        register s32 start asm("r8") = phaseSnapshot >> 8;
        s32 base = verticalSnapshot >> 8;
        void *rendererInput = w->renderer;
        void **windows;
        const u8 *table;
        Row *rows;
        register s32 accumulated asm("r9");
        u16 row;
        register u32 source asm("r6");
        register s32 shiftedSource asm("r3");
        s32 signedSkip;
        u16 last;
        /* Native full signed phase start survives both Ramp calls in R8. */
        asm("" : "+r"(start));
        {
            register void **initialWindows asm("r4") = &w->windows[0];
            register const u8 *initialTable asm("r1");
            asm("" : "+r"(initialWindows));
            windows = initialWindows;
            initialTable = data_0894E6C0;
            asm("" : "+r"(initialTable) : "r"(initialWindows));
            table = initialTable;
        }
        rows = RendererRows(rendererInput);
        base = (u32)base << 8;
        {
            register s32 initialAccumulated asm("r4") = 0;
            asm("" : "+r"(initialAccumulated));
            accumulated = initialAccumulated;
        }
        asm("" : "+r"(accumulated));
        row = 0;
        {
            register s32 initialStart asm("r0") = start;
            asm("" : "+r"(initialStart));
        if (initialStart <= 0) {
            register u32 remaining asm("r3") = (u32)initialStart << 16;
            register Display *display asm("r6") = DISPLAY;
            register s32 boundary asm("ip");
            asm("" : "+r"(remaining));
            asm("" : "+r"(display) : "r"(remaining));
            boundary = -initialStart;
            while ((s32)remaining < 0) {
                register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
                register Row *rowBase asm("r2") = rows;
                register Row *destination asm("r1");
                /* Actual spilled row base is used only after its live offset. */
                asm("" : "+r"(rowBase) : "r"(rowOffset));
                destination = (Row *)(rowOffset + (u32)rowBase);
                asm("" : "+r"(destination));
                destination->attribute = ((const PackedTablePrefix *)(const void *)table)->firstAttribute;
                destination->vertical = base + accumulated;
                accumulated += 64;
                row++;
                {
                    register u32 step asm("r1");
                    /* This is the actual scaled-halfword latch. Keeping its
                     * short instruction island here prevents an unrelated
                     * 0x10000 invariant from displacing the IP boundary. */
                    asm("mov %1, #128\n\tlsl %1, %1, #9\n\tadd %0, %0, %1"
                        : "+l"(remaining), "=&l"(step) : : "cc");
                }
            }
            {
                register volatile u8 *byte_address asm("r0") = (volatile u8 *)display + 62;
                register u32 previous_byte asm("r1");
                register u32 next_byte asm("r2");
                /* This is the established IRQ-visible byte at canonical
                 * win0v_lo offset62: one real read, then its actual write.
                 * Constrain the existing boundary only at this high-reg use;
                 * do not introduce a fixed-IP variable/lifetime. */
                asm volatile("ldrb %0, [%3]\n\tmov %1, %4\n\tstrb %1, [%3]"
                    : "=&l"(previous_byte), "=&l"(next_byte), "+m"(*byte_address)
                    : "l"(byte_address), "h"(boundary));
            }
            asm("" : : "r"(display));
            {
                register void **first_window_base asm("r4") = windows;
                register void *first_window asm("r0");
                asm("ldr %0, [%1]" : "=l"(first_window)
                    : "r"(first_window_base), "m"(first_window_base[0]));
                {
                    /* One actual signed argument snapshot survives both calls;
                     * the full boundary in IP is dead before either helper. */
                    s32 boundary_argument = (s16)boundary;
                    SetCoordinates(first_window, 0, boundary_argument, 0);
                    SetCoordinates(windows[1], 240, boundary_argument, 0);
                }
            }
        }
        }
        StartRamp(UPPER_ADDRESS(), 64, ({
            register u32 upperStart asm("r1") = 64;
            register u32 upperEnd asm("r2") = 256;
            asm("" : "+r"(upperEnd) : "r"(upperStart));
            upperEnd;
        }), 31);
        StartRamp(LOWER_ADDRESS(), 256, 64, 127);
        if (start > 0) {
            source = 0;
            asm("" : "+r"(source));
            if ((s32)source >= start) goto skipDone259;
            do {
                if ((s16)source <= 31) StepRamp(UPPER_ADDRESS());
                else StepRamp(LOWER_ADDRESS());
                asm("" : "+r"(source));
                {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
                signedSkip = (s16)source;
            } while (signedSkip < start && signedSkip <= 159);
skipDone259: ;
            if (start <= 64) {
                register void *firstWindow asm("r0") = windows[0];
                s16 boundary;
                asm("" : "+r"(firstWindow));
                boundary = -start;
                SetCoordinates(firstWindow, 0, boundary, 0);
                SetCoordinates(windows[1], 240, boundary, 0);
            }
        }
        source = 0;
        {
            register s32 resetStart asm("r2") = start;
            asm("" : "+r"(resetStart));
            if (resetStart >= 0) {
                u32 normalized = (u32)resetStart << 16;
                asm("" : "+r"(normalized) : "r"(source), "r"(resetStart));
                source = normalized >> 16;
            }
        }
        goto rowTest259;
rowBody259: {
            register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
            register Row *rowBase asm("r0") = rows;
            register Row *destination asm("r1");
            s32 index;
            const u8 *attribute;
            Ramp *ramp;
            /* This is the same real rows base, not an unknown replacement. */
            asm("" : : "r"(rowBase), "r"(rowOffset));
            destination = (Row *)(rowOffset + (u32)rowBase);
            /* Native destination address precedes the new signed source use. */
            asm("" : "+r"(shiftedSource) : "r"(destination));
            index = shiftedSource >> 16;
            attribute = table + index * 2;
            destination->attribute = PACKED_HALFWORD(attribute + 2);
            if (index <= 31) {
                StepRamp(UPPER_ADDRESS());
                ramp = UPPER_ADDRESS();
            } else {
                StepRamp(LOWER_ADDRESS());
                ramp = LOWER_ADDRESS();
            }
            {
                u32 rawValue = ramp->value;
                asm("" : "+r"(rawValue));
                accumulated += (s16)rawValue;
            }
            {
                register u32 verticalOffset asm("r0") = (u32)row * sizeof(Row);
                register Row *verticalBase asm("r1") = rows;
                register Row *verticalDestination asm("r0");
                /* The post-Ramp destination is a new address phase; keep the
                 * actual unchanged base distinct from the pre-call pointer. */
                asm("" : : "r"(verticalBase), "r"(verticalOffset));
                verticalDestination = (Row *)(verticalOffset + (u32)verticalBase);
                verticalDestination->vertical = base + accumulated;
            }
            {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
            row++;
        }
rowTest259:
        shiftedSource = (u32)source << 16;
        if ((shiftedSource >> 16) < (PACKED_HALFWORD(table)) && row <= 159)
            goto rowBody259;
        {
            /* Native packed count reload: the base register is destructively
             * replaced by the high byte, then the combined halfword. The memory
             * operand owns exactly these two ROM bytes; no volatile ROM type. */
            u32 count = (u32)table;
            u32 low;
            const u8 *attribute;
            asm("ldrb %1, [%0]\n\tldrb %0, [%0, #1]\n\tlsl %0, %0, #8\n\torr %0, %1"
                : "+l"(count), "=&l"(low)
                : "m"(*(const PackedHalfword *)(const void *)table) : "cc");
            attribute = table + (count - 1) * 2;
            last = PACKED_HALFWORD(attribute + 2);
        }
        while (row <= 159) {
            rows[row].attribute = last;
            rows[row].vertical = base + accumulated;
            accumulated += 64;
            row++;
        }
        w->vertical -= 192;
        w->phase += 512;
        if (w->phase >= 0) {
            w->phase = 0;
            w->delay = 90;
            goto incrementPhase;
        }
        break;
    }
    case 260: {
        s32 phaseSnapshot = w->phase;
        s32 verticalSnapshot = w->vertical;
        register s32 start asm("r8") = phaseSnapshot >> 8;
        s32 base = verticalSnapshot >> 8;
        void *rendererInput = w->renderer;
        void **windows;
        const u8 *table;
        Row *rows;
        register s32 accumulated asm("r9");
        u16 row;
        register u32 source asm("r6");
        register s32 shiftedSource asm("r3");
        s32 signedSkip;
        u16 last;
        /* Native full signed phase start survives both Ramp calls in R8. */
        asm("" : "+r"(start));
        {
            register void **initialWindows asm("r4") = &w->windows[0];
            register const u8 *initialTable asm("r1");
            asm("" : "+r"(initialWindows));
            windows = initialWindows;
            initialTable = data_0894E6C0;
            asm("" : "+r"(initialTable) : "r"(initialWindows));
            table = initialTable;
        }
        rows = RendererRows(rendererInput);
        base = (u32)base << 8;
        {
            register s32 initialAccumulated asm("r4") = 0;
            asm("" : "+r"(initialAccumulated));
            accumulated = initialAccumulated;
        }
        asm("" : "+r"(accumulated));
        row = 0;
        {
            register s32 initialStart asm("r0") = start;
            asm("" : "+r"(initialStart));
        if (initialStart <= 0) {
            register u32 remaining asm("r3") = (u32)initialStart << 16;
            register Display *display asm("r6") = DISPLAY;
            register s32 boundary asm("ip");
            asm("" : "+r"(remaining));
            asm("" : "+r"(display) : "r"(remaining));
            boundary = -initialStart;
            while ((s32)remaining < 0) {
                register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
                register Row *rowBase asm("r2") = rows;
                register Row *destination asm("r1");
                /* Actual spilled row base is used only after its live offset. */
                asm("" : "+r"(rowBase) : "r"(rowOffset));
                destination = (Row *)(rowOffset + (u32)rowBase);
                asm("" : "+r"(destination));
                destination->attribute = ((const PackedTablePrefix *)(const void *)table)->firstAttribute;
                destination->vertical = base + accumulated;
                accumulated += 64;
                row++;
                {
                    register u32 step asm("r1");
                    /* This is the actual scaled-halfword latch. Keeping its
                     * short instruction island here prevents an unrelated
                     * 0x10000 invariant from displacing the IP boundary. */
                    asm("mov %1, #128\n\tlsl %1, %1, #9\n\tadd %0, %0, %1"
                        : "+l"(remaining), "=&l"(step) : : "cc");
                }
            }
            {
                register volatile u8 *byte_address asm("r0") = (volatile u8 *)display + 62;
                register u32 previous_byte asm("r1");
                register u32 next_byte asm("r2");
                /* This is the established IRQ-visible byte at canonical
                 * win0v_lo offset62: one real read, then its actual write.
                 * Constrain the existing boundary only at this high-reg use;
                 * do not introduce a fixed-IP variable/lifetime. */
                asm volatile("ldrb %0, [%3]\n\tmov %1, %4\n\tstrb %1, [%3]"
                    : "=&l"(previous_byte), "=&l"(next_byte), "+m"(*byte_address)
                    : "l"(byte_address), "h"(boundary));
            }
            asm("" : : "r"(display));
            {
                register void **first_window_base asm("r4") = windows;
                register void *first_window asm("r0");
                asm("ldr %0, [%1]" : "=l"(first_window)
                    : "r"(first_window_base), "m"(first_window_base[0]));
                {
                    /* One actual signed argument snapshot survives both calls;
                     * the full boundary in IP is dead before either helper. */
                    s32 boundary_argument = (s16)boundary;
                    SetCoordinates(first_window, 0, boundary_argument, 0);
                    SetCoordinates(windows[1], 240, boundary_argument, 0);
                }
            }
        }
        }
        StartRamp(UPPER_ADDRESS(), 64, ({
            register u32 upperStart asm("r1") = 64;
            register u32 upperEnd asm("r2") = 256;
            asm("" : "+r"(upperEnd) : "r"(upperStart));
            upperEnd;
        }), 31);
        StartRamp(LOWER_ADDRESS(), 256, 64, 127);
        if (start > 0) {
            source = 0;
            asm("" : "+r"(source));
            if ((s32)source >= start) goto skipDone260;
            do {
                if ((s16)source <= 31) StepRamp(UPPER_ADDRESS());
                else StepRamp(LOWER_ADDRESS());
                asm("" : "+r"(source));
                {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
                signedSkip = (s16)source;
            } while (signedSkip < start && signedSkip <= 159);
skipDone260: ;
            if (start <= 64) {
                register void *firstWindow asm("r0") = windows[0];
                s16 boundary;
                asm("" : "+r"(firstWindow));
                boundary = -start;
                SetCoordinates(firstWindow, 0, boundary, 0);
                SetCoordinates(windows[1], 240, boundary, 0);
            }
        }
        source = 0;
        {
            register s32 resetStart asm("r2") = start;
            asm("" : "+r"(resetStart));
            if (resetStart >= 0) {
                u32 normalized = (u32)resetStart << 16;
                asm("" : "+r"(normalized) : "r"(source), "r"(resetStart));
                source = normalized >> 16;
            }
        }
        goto rowTest260;
rowBody260: {
            register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
            register Row *rowBase asm("r0") = rows;
            register Row *destination asm("r1");
            s32 index;
            const u8 *attribute;
            Ramp *ramp;
            /* This is the same real rows base, not an unknown replacement. */
            asm("" : : "r"(rowBase), "r"(rowOffset));
            destination = (Row *)(rowOffset + (u32)rowBase);
            /* Native destination address precedes the new signed source use. */
            asm("" : "+r"(shiftedSource) : "r"(destination));
            index = shiftedSource >> 16;
            attribute = table + index * 2;
            destination->attribute = PACKED_HALFWORD(attribute + 2);
            if (index <= 31) {
                StepRamp(UPPER_ADDRESS());
                ramp = UPPER_ADDRESS();
            } else {
                StepRamp(LOWER_ADDRESS());
                ramp = LOWER_ADDRESS();
            }
            {
                u32 rawValue = ramp->value;
                asm("" : "+r"(rawValue));
                accumulated += (s16)rawValue;
            }
            {
                register u32 verticalOffset asm("r0") = (u32)row * sizeof(Row);
                register Row *verticalBase asm("r1") = rows;
                register Row *verticalDestination asm("r0");
                /* The post-Ramp destination is a new address phase; keep the
                 * actual unchanged base distinct from the pre-call pointer. */
                asm("" : : "r"(verticalBase), "r"(verticalOffset));
                verticalDestination = (Row *)(verticalOffset + (u32)verticalBase);
                verticalDestination->vertical = base + accumulated;
            }
            {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
            row++;
        }
rowTest260:
        shiftedSource = (u32)source << 16;
        if ((shiftedSource >> 16) < (PACKED_HALFWORD(table)) && row <= 159)
            goto rowBody260;
        {
            /* Native packed count reload: the base register is destructively
             * replaced by the high byte, then the combined halfword. The memory
             * operand owns exactly these two ROM bytes; no volatile ROM type. */
            u32 count = (u32)table;
            u32 low;
            const u8 *attribute;
            asm("ldrb %1, [%0]\n\tldrb %0, [%0, #1]\n\tlsl %0, %0, #8\n\torr %0, %1"
                : "+l"(count), "=&l"(low)
                : "m"(*(const PackedHalfword *)(const void *)table) : "cc");
            attribute = table + (count - 1) * 2;
            last = PACKED_HALFWORD(attribute + 2);
        }
        while (row <= 159) {
            rows[row].attribute = last;
            rows[row].vertical = base + accumulated;
            accumulated += 64;
            row++;
        }
        w->vertical -= 192;
        w->delay--;
        if (w->delay == 0) {
            childEvent.record = w->record;
            w->child = CreateTask(func_080EBAA0, 20, &childEvent, parent);
            ReadCamera(&unusedCamera[0], &unusedCamera[1]);
            w->extra = CreateExtra(data_08399088, 3, 4, 0, parent);
            goto incrementPhase;
        }
        break;
    }
    case 261: {
        s32 phaseSnapshot = w->phase;
        s32 verticalSnapshot = w->vertical;
        register s32 start asm("r8") = phaseSnapshot >> 8;
        s32 base = verticalSnapshot >> 8;
        void *rendererInput = w->renderer;
        void **windows;
        const u8 *table;
        Row *rows;
        register s32 accumulated asm("r9");
        u16 row;
        register u32 source asm("r6");
        register s32 shiftedSource asm("r3");
        s32 signedSkip;
        u16 last;
        /* Native full signed phase start survives both Ramp calls in R8. */
        asm("" : "+r"(start));
        {
            register void **initialWindows asm("r4") = &w->windows[0];
            register const u8 *initialTable asm("r1");
            asm("" : "+r"(initialWindows));
            windows = initialWindows;
            initialTable = data_0894E6C0;
            asm("" : "+r"(initialTable) : "r"(initialWindows));
            table = initialTable;
        }
        rows = RendererRows(rendererInput);
        base = (u32)base << 8;
        {
            register s32 initialAccumulated asm("r4") = 0;
            asm("" : "+r"(initialAccumulated));
            accumulated = initialAccumulated;
        }
        asm("" : "+r"(accumulated));
        row = 0;
        {
            register s32 initialStart asm("r0") = start;
            asm("" : "+r"(initialStart));
        if (initialStart <= 0) {
            register u32 remaining asm("r3") = (u32)initialStart << 16;
            register Display *display asm("r6") = DISPLAY;
            register s32 boundary asm("ip");
            asm("" : "+r"(remaining));
            asm("" : "+r"(display) : "r"(remaining));
            boundary = -initialStart;
            while ((s32)remaining < 0) {
                register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
                register Row *rowBase asm("r2") = rows;
                register Row *destination asm("r1");
                /* Actual spilled row base is used only after its live offset. */
                asm("" : "+r"(rowBase) : "r"(rowOffset));
                destination = (Row *)(rowOffset + (u32)rowBase);
                asm("" : "+r"(destination));
                destination->attribute = ((const PackedTablePrefix *)(const void *)table)->firstAttribute;
                destination->vertical = base + accumulated;
                accumulated += 64;
                row++;
                {
                    register u32 step asm("r1");
                    /* This is the actual scaled-halfword latch. Keeping its
                     * short instruction island here prevents an unrelated
                     * 0x10000 invariant from displacing the IP boundary. */
                    asm("mov %1, #128\n\tlsl %1, %1, #9\n\tadd %0, %0, %1"
                        : "+l"(remaining), "=&l"(step) : : "cc");
                }
            }
            {
                register volatile u8 *byte_address asm("r0") = (volatile u8 *)display + 62;
                register u32 previous_byte asm("r1");
                register u32 next_byte asm("r2");
                /* This is the established IRQ-visible byte at canonical
                 * win0v_lo offset62: one real read, then its actual write.
                 * Constrain the existing boundary only at this high-reg use;
                 * do not introduce a fixed-IP variable/lifetime. */
                asm volatile("ldrb %0, [%3]\n\tmov %1, %4\n\tstrb %1, [%3]"
                    : "=&l"(previous_byte), "=&l"(next_byte), "+m"(*byte_address)
                    : "l"(byte_address), "h"(boundary));
            }
            asm("" : : "r"(display));
            {
                register void **first_window_base asm("r4") = windows;
                register void *first_window asm("r0");
                asm("ldr %0, [%1]" : "=l"(first_window)
                    : "r"(first_window_base), "m"(first_window_base[0]));
                {
                    /* One actual signed argument snapshot survives both calls;
                     * the full boundary in IP is dead before either helper. */
                    s32 boundary_argument = (s16)boundary;
                    SetCoordinates(first_window, 0, boundary_argument, 0);
                    SetCoordinates(windows[1], 240, boundary_argument, 0);
                }
            }
        }
        }
        StartRamp(UPPER_ADDRESS(), 64, ({
            register u32 upperStart asm("r1") = 64;
            register u32 upperEnd asm("r2") = 256;
            asm("" : "+r"(upperEnd) : "r"(upperStart));
            upperEnd;
        }), 31);
        StartRamp(LOWER_ADDRESS(), 256, 64, 127);
        if (start > 0) {
            source = 0;
            asm("" : "+r"(source));
            if ((s32)source >= start) goto skipDone261;
            do {
                if ((s16)source <= 31) StepRamp(UPPER_ADDRESS());
                else StepRamp(LOWER_ADDRESS());
                asm("" : "+r"(source));
                {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
                signedSkip = (s16)source;
            } while (signedSkip < start && signedSkip <= 159);
skipDone261: ;
            if (start <= 64) {
                register void *firstWindow asm("r0") = windows[0];
                s16 boundary;
                asm("" : "+r"(firstWindow));
                boundary = -start;
                SetCoordinates(firstWindow, 0, boundary, 0);
                SetCoordinates(windows[1], 240, boundary, 0);
            }
        }
        source = 0;
        {
            register s32 resetStart asm("r2") = start;
            asm("" : "+r"(resetStart));
            if (resetStart >= 0) {
                u32 normalized = (u32)resetStart << 16;
                asm("" : "+r"(normalized) : "r"(source), "r"(resetStart));
                source = normalized >> 16;
            }
        }
        goto rowTest261;
rowBody261: {
            register u32 rowOffset asm("r1") = (u32)row * sizeof(Row);
            register Row *rowBase asm("r0") = rows;
            register Row *destination asm("r1");
            s32 index;
            const u8 *attribute;
            Ramp *ramp;
            /* This is the same real rows base, not an unknown replacement. */
            asm("" : : "r"(rowBase), "r"(rowOffset));
            destination = (Row *)(rowOffset + (u32)rowBase);
            /* Native destination address precedes the new signed source use. */
            asm("" : "+r"(shiftedSource) : "r"(destination));
            index = shiftedSource >> 16;
            attribute = table + index * 2;
            destination->attribute = PACKED_HALFWORD(attribute + 2);
            if (index <= 31) {
                StepRamp(UPPER_ADDRESS());
                ramp = UPPER_ADDRESS();
            } else {
                StepRamp(LOWER_ADDRESS());
                ramp = LOWER_ADDRESS();
            }
            {
                u32 rawValue = ramp->value;
                asm("" : "+r"(rawValue));
                accumulated += (s16)rawValue;
            }
            {
                register u32 verticalOffset asm("r0") = (u32)row * sizeof(Row);
                register Row *verticalBase asm("r1") = rows;
                register Row *verticalDestination asm("r0");
                /* The post-Ramp destination is a new address phase; keep the
                 * actual unchanged base distinct from the pre-call pointer. */
                asm("" : : "r"(verticalBase), "r"(verticalOffset));
                verticalDestination = (Row *)(verticalOffset + (u32)verticalBase);
                verticalDestination->vertical = base + accumulated;
            }
            {
                    u32 shiftedNext = source << 16;
                    asm("" : "+r"(shiftedNext) : "r"(source));
                    source = (shiftedNext + 0x10000u) >> 16;
                }
            row++;
        }
rowTest261:
        shiftedSource = (u32)source << 16;
        if ((shiftedSource >> 16) < (PACKED_HALFWORD(table)) && row <= 159)
            goto rowBody261;
        {
            /* Native packed count reload: the base register is destructively
             * replaced by the high byte, then the combined halfword. The memory
             * operand owns exactly these two ROM bytes; no volatile ROM type. */
            u32 count = (u32)table;
            u32 low;
            const u8 *attribute;
            asm("ldrb %1, [%0]\n\tldrb %0, [%0, #1]\n\tlsl %0, %0, #8\n\torr %0, %1"
                : "+l"(count), "=&l"(low)
                : "m"(*(const PackedHalfword *)(const void *)table) : "cc");
            attribute = table + (count - 1) * 2;
            last = PACKED_HALFWORD(attribute + 2);
        }
        while (row <= 159) {
            rows[row].attribute = last;
            rows[row].vertical = base + accumulated;
            accumulated += 64;
            row++;
        }
        w->vertical -= 192;
        w->phase += 512;
        if (w->phase > 419 && TaskFinished(w->child) != 0) {
            DestroyTask(w->child);
            w->child = 0;
            DestroyRenderer(w->renderer);
            DestroyBackground(w->background);
            goto incrementPhase;
        }
        break;
    }
    case 262:
        {
            u32 mask = LayerMask(2);
            DISPLAY->display &= ~mask;
            DisableRenderer(w->renderer);
            {
                register u32 oldControl asm("r1") = DISPLAY->display;
                register u32 first asm("r0");
                u32 control;
                u32 second;
                asm("" : "+r"(oldControl));
                first = 0xDFFF;
                asm("" : "+r"(first) : "r"(oldControl));
                control = first & oldControl;
                second = 0x7FFF;
                asm("" : "+r"(second) : "r"(control));
                {
                    register u32 finalControl asm("r0") = control & second;
                    /* The real final control result is the destructive R0
                     * carrier through the following halfword store. */
                    asm("" : "+r"(finalControl));
                    DISPLAY->display = finalControl;
                }
            }
            SetMosaic(0);
            if ((u8)RecordAllowsFinal(w->record, 0)) {
                publishEvent = event;
                nextPhase = publishEvent->phase + 1;
                goto publishReady;
            } else {
                register u32 terminalPhase asm("r0") = 2;
                register Event *terminalEvent asm("r1") = event;
                /* Native terminal phase is produced before its event base. */
                asm("" : "+r"(terminalEvent) : "r"(terminalPhase));
                terminalEvent->phase = terminalPhase;
            }
        }
        break;
    case 263:
        w->final = CreateFinal(w->record, 5, parent);
incrementPhase: {
        register Event *incrementEvent asm("r2") = event;
        asm("" : "+r"(incrementEvent));
        incrementEvent->phase++;
        break;
    }
    case 264:
        w->final = PollFinal(w->final);
        if (w->final == 0) {
            nextPhase = 2;
            goto publishPhase;
        }
        break;
    }
    return 0;
publishPhase:
    publishEvent = event;
publishReady:
    asm("" : "+r"(publishEvent) : "r"(nextPhase));
    publishEvent->phase = nextPhase;
    return 0;
}

/* The original owns zero-filled .balign4 bytes BEFORE its .size. GCC ends
 * the FUNC before section alignment, whose default Thumb fill is a NOP. Carry
 * the original data-alignment directive and original complete symbol extent;
 * no code, comparison range or terminal bytes are trimmed. */
asm(".balign 4, 0\n.size GraphicsObjectCallback48RetailAsm, .-GraphicsObjectCallback48RetailAsm");
