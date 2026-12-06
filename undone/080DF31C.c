#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"

typedef struct {
    u16 event;
    u16 pad02;
    u32 record;
    u32 descriptor;
    u8 pad12[8];
    u16 delay;
    u16 flags;
} EventRecord;

typedef struct {
    u8 unknown_00[14];
    u16 size;
    u8 priority;
    u8 unknown_11[7];
} DefinitionEntry;

typedef struct {
    u16 delay;
    s16 x;
    s16 y;
    u16 flags;
    u32 record;
    u32 out12;
    u32 out16;
    u32 task20;
    u32 task24;
    u32 task28;
    u32 task32;
    u8 descriptor[16];
    DefinitionEntry definitions[2];
} WorkBlock;

typedef struct {
    s16 first;
    s16 second;
} LayerCoordinates;

/* Typed original data bindings; readonly ROM callback word and IRQ LCD shadow. */
typedef void (*BufferCopier)(void *, const void *, u32);
extern BufferCopier const data_0836D4BC[];
extern const u8 data_0839562C[48], data_0839565C[], data_08395668[];
extern const u16 data_08149B80[4];
extern u8 data_03003860[];
extern volatile u8 data_03000940[70];

extern void RetailCall_08142250(u32, u32, u32, u32);
extern u32 RetailCall_080dc1e8(u32, u32, u32, u32, u32, u32, u32);
extern u32 RetailCall_080dba5c(u32);
extern void RetailCall_081443fc(u32, u32, u32);
extern u32 RetailCall_08003a74(u32);
extern u32 RetailCall_08003a80(u32);
extern void RetailCall_080034b8(u32, u32);
extern void RetailCall_080dbdc8(u32, u32, u32);
extern void RetailCall_080dc224(u32, s32, s32, u32, u32);
extern void RetailCall_08003508(s32, u32);
extern void RetailCall_08003558(s32, u32);
extern void RetailCall_081482d4(u32, u32, u32, u32);
extern u32 RetailCall_080d3e9c(u32, u32);
extern u32 RetailCall_080035a8(u32);
extern u32 RetailCall_080d3f08(u32);
extern void RetailCall_080dbeb4(u32, u32);
extern u32 RetailCall_080d6098(s32, s32, u32, u32, u32, u32, u32, u32);
extern u32 RetailCall_080035d0(u32);
extern u32 RetailCall_080dfd8c(u32, u32, u32, u32, u32);
extern u32 RetailCall_080d6134(u32);

u32 RemainingBand43_000DF31C(u32 incoming_parent, EventRecord *event, WorkBlock *incoming_work)
{
    register WorkBlock *entry_work asm("r2") = incoming_work;
    WorkBlock *work;
    const u8 *descriptor;
    u16 template_bytes[4];
    s16 layer_first;
    s16 layer_second;
    u32 result;
    u32 first_attribute;
    u32 second_attribute;
    register u32 combined_attributes asm("r5");
    u16 attribute;
    u32 layer_mask;
    u32 layer_byte;
    u16 masked_flag;
    u32 event_flags;
    u32 tested_flags;
    register u32 pause_mask asm("r4");
    register EventRecord *write_event_base asm("r3");
    u32 phase_to_store;
    s32 x;
    s16 y;
    u32 y_offset;
    s32 signed_y_offset;
    u16 selected_template_word;
    register u32 parent asm("r9") = incoming_parent;
    register EventRecord *event_cursor asm("r8") = event;

    __asm__ volatile ("" : "+r"(parent), "+r"(event_cursor), "+r"(entry_work));
    work = entry_work;
    event_flags = work->flags;
    pause_mask = 0x8000;
    /* Actual MOV mask -> result, then destructive AND of the halfword read. */
    __asm__("mov %0, %1\n\tand %0, %2"
        : "=&l"(tested_flags) : "l"(pause_mask), "l"(event_flags) : "cc");
    if (tested_flags != 0) {
        return 0;
    }

    switch (event_cursor->event) {
    case 0: {
        register const EventRecord *event_zero_source asm("r1") = event_cursor;
        __asm__ volatile ("" : "+r"(event_zero_source));
        work->record = event_zero_source->record;
        descriptor = (const u8 *)event_zero_source->descriptor;
        work->descriptor[0] = descriptor[0];
        work->descriptor[1] = descriptor[1];
        work->descriptor[2] = descriptor[2];
        *(u16 *)&work->descriptor[4] = *(const u16 *)&descriptor[4];
        *(u16 *)&work->descriptor[6] = *(const u16 *)&descriptor[6];
        *(u32 *)&work->descriptor[8] = *(const u32 *)&descriptor[8];
        *(u32 *)&work->descriptor[12] = *(const u32 *)&descriptor[12];

        data_0836D4BC[0](work->definitions, data_0839562C, 48);
        work->definitions[0].size = *(u16 *)&work->descriptor[4];
        work->definitions[0].priority = work->descriptor[2];
        work->definitions[1].size = *(u16 *)&work->descriptor[6];
        work->definitions[1].priority = work->descriptor[2];

        work->task28 = RetailCall_080dc1e8(
            work->record, 0, 0, work->descriptor[1],
            *(u32 *)&work->descriptor[8],
            *(u32 *)&work->descriptor[12], ({ register u32 parent_argument asm("r2");
                __asm__("mov %0, %1" : "=l"(parent_argument) : "h"(parent));
                parent_argument; }));
        {
            register const EventRecord *completed_event asm("r3") = event_cursor;
            /* Original MOV R3,R8 supplies the real post-call event base. */
            __asm__("mov %0, %1" : "=l"(completed_event) : "h"(event_cursor));
            work->delay = (u16)(completed_event->delay + 1);
            work->flags = completed_event->flags;
        }
        return 0;
    }

    case 1:
        return 0;

    case 0x100:
        if (work->delay != 0) {
            work->delay = (u16)(work->delay - 1);
            if (work->delay != 0) {
                return 0;
            }
        }
        work->task28 = RetailCall_080dba5c(work->task28);
        if (work->task28 != 0) {
            break;
        }
        goto advance_event;


    case 0x101:
        RetailCall_081443fc((u32)template_bytes, (u32)data_08149B80, 8);
        if (work->delay != 0) {
            work->delay = (u16)(work->delay - 1);
            if (work->delay != 0) {
                return 0;
            }
        }

        masked_flag = (u16)(work->flags & 8);
        layer_byte = masked_flag ? 1 : 0;
        combined_attributes = RetailCall_08003a74(*(u32 *)&work->descriptor[12]);
        second_attribute = RetailCall_08003a80(0x06008000);
        combined_attributes |= second_attribute;
        selected_template_word = template_bytes[layer_byte];
        combined_attributes |= selected_template_word;
        __asm__("" : "+r"(combined_attributes));
        combined_attributes = (u16)combined_attributes;
        __asm__ volatile ("" : "+r"(combined_attributes));
        RetailCall_080034b8(combined_attributes, work->descriptor[0]);

        RetailCall_080dbdc8(work->record, (u32)&work->x, (u32)&work->y);
        RetailCall_080dc224(work->record, work->x, work->y,
                            (u32)&layer_first,
                            (u32)&layer_second);
        RetailCall_08003508(layer_first, work->descriptor[0]);
        RetailCall_08003558(layer_second, work->descriptor[0]);

        if ((work->flags & 4) == 0) {
            u32 tile_address;
            tile_address = (u32)data_03003860 + ((u32)work->descriptor[1] << 5);
            RetailCall_081482d4(tile_address, tile_address, 16, 8);
            work->task24 = RetailCall_080d3e9c((u32)data_0839565C, parent);
        }

        {
            register u32 enable_mask asm("r0") =
                RetailCall_080035a8(work->descriptor[0]);
            register u32 enabled_display asm("r1") =
                g_control_flags_03000940.display;
            __asm__("" : "+r"(enabled_display) : "r"(enable_mask));
            enabled_display |= enable_mask;
            __asm__("" : "+r"(enabled_display));
            g_control_flags_03000940.display = enabled_display;
        }
        write_event_base = event_cursor;
        __asm__ volatile ("" : "+r"(write_event_base));
        phase_to_store = write_event_base->event + 1;
        goto write_event;


    case 0x102:
        work->task24 = RetailCall_080d3f08(work->task24);
        if (work->task24 != 0) {
            return 0;
        }
        if ((work->flags & 2) != 0) {
            register u32 paused_flags asm("r0");
            __asm__("mov %0, %1\n\torr %0, %2"
                : "=&l"(paused_flags) : "l"(pause_mask), "l"(work->flags) : "cc");
            work->flags = (u16)paused_flags;
        }
advance_event:
        {
            register EventRecord *advance_base asm("r1") = event_cursor;
            __asm__ volatile ("" : "+r"(advance_base));
            advance_base->event = advance_base->event + 1;
        }
        return 0;

    case 0x103:
        {
            register u32 one_bit asm("r0") = 1;
            __asm__("and %0, %1" : "+l"(one_bit) : "l"(event_flags) : "cc");
            if (one_bit == 0) {
                RetailCall_080dbeb4(work->record, 0);
            }
        }
        y_offset = 0;
        if ((work->flags & 0x20) != 0) {
            y_offset = (u16)-20;
        }
        __asm__("" : "+l"(y_offset));
        x = work->x;
        {
            register s32 coordinate_y asm("r1");
            register u32 offset_scratch asm("r2") = y_offset;
            /* Original signed working phase, with the actual y halfword read. */
            __asm__("lsl %0, %1, #16\n\t"
                    "asr %0, %0, #16\n\t"
                    "ldrh %1, [%2, #4]\n\t"
                    "add %0, %0, %1"
                : "=&l"(coordinate_y), "+l"(offset_scratch)
                : "l"(work), "m"(work->y) : "cc");
            y = (s16)coordinate_y;
        }
        work->task20 = RetailCall_080d6098(
            x, y, 0, 1, 2, (u32)&work->out12,
            (u32)&work->definitions[0], ({ register u32 parent_argument asm("r3");
                __asm__("mov %0, %1" : "=l"(parent_argument) : "h"(parent));
                parent_argument; }));

        result = RetailCall_080035d0(work->descriptor[0]);
        g_control_flags_03000940.winout_hi = (u8)(63 & ~result);
        g_control_flags_03000940.winout_lo = 63;
        {
            u32 old_display = g_control_flags_03000940.display;
            register u32 new_display asm("r0") = pause_mask;
            __asm__("" : "+r"(new_display) : "l"(old_display));
            new_display |= old_display;
            __asm__("" : "+r"(new_display));
            g_control_flags_03000940.display = new_display;
        }
        if ((work->flags & 0x40) == 0) {
            work->task32 = RetailCall_080dfd8c((u32)data_08395668, 1, 4, 0,
                ({ register u32 parent_argument asm("r1");
                __asm__("mov %0, %1" : "=l"(parent_argument) : "h"(parent));
                parent_argument; }));
        }
        work->delay = 70;
        {
            register EventRecord *advance_base asm("r2") = event_cursor;
            __asm__ volatile ("" : "+r"(advance_base));
            advance_base->event = advance_base->event + 1;
        }
        return 0;

    case 0x104:
        if (work->delay != 0) {
            work->delay = (u16)(work->delay - 1);
            if (work->delay == 0) {
                {
                    register u32 clear_mask asm("r0") =
                        RetailCall_080035a8(work->descriptor[0]);
                    register u32 cleared_display asm("r1") =
                        g_control_flags_03000940.display;
                    __asm__("" : "+r"(cleared_display) : "r"(clear_mask));
                    cleared_display &= ~clear_mask;
                    __asm__("" : "+r"(cleared_display));
                    cleared_display &= 0x7fff;
                    __asm__("" : "+r"(cleared_display));
                    g_control_flags_03000940.display = cleared_display;
                }
            }
        }
        work->task20 = RetailCall_080d6134(work->task20);
        if (work->task20 == 0) {
            phase_to_store = 2;
            write_event_base = event_cursor;
            __asm__ volatile ("" : "+r"(write_event_base) : "l"(phase_to_store));
            goto write_event;
        }
        return 0;

    default:
        return 0;
    }
    return 0;
write_event:
    write_event_base->event = phase_to_store;
    return 0;
}
