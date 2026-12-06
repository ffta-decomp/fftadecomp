#define ADDRESS_0200F440 0x0200F440
#define ADDRESS_0836D4BC 0x0836D4BC

#include "ffta/unsigned_types.h"
typedef void (*CopyCallback)(void *, const void *, int);
extern void CallCopy(void *, const void *, int, CopyCallback);
extern void Overlay(u8 *, const u8 *);
extern u32 Divide(u32, u32);
extern u32 Remainder(u32, u32);
extern void *NextRequest(void);
extern void QueueCopy32(void *, const void *, void *, u16);

void TaskConstructor45_0002BD90(u8 *scratch, u32 input_number, u32 input_offset)
{
    register u32 number __asm__("r5") = (u16)input_number;
    register u32 saved_number __asm__("r9") = number;
    register u32 offset __asm__("sl") = (u16)input_offset;
    register u8 *incoming __asm__("r0") = scratch;
    register u8 *context __asm__("r4");
    register u8 *glyphs __asm__("r8");
    u8 *output;
    CopyCallback *copy_cell;
    /* True entry snapshots persist while the context bases are constructed. */
    __asm__("" : "+r"(number), "+r"(saved_number), "+r"(offset), "+r"(incoming));
    context = *(u8 **)ADDRESS_0200F440;
    glyphs = context + 0x65C;
    __asm__("" : : "r"(incoming), "r"(glyphs));
    output = incoming;
    copy_cell = (CopyCallback *)ADDRESS_0836D4BC;
    CallCopy(output, context + 0x8DC, 32, *copy_cell);
    if (number == 0) {
        CallCopy(output + 32, context + 0xB1C, 32, *copy_cell);
    } else {
        u32 digit_offset = (u16)Divide(number, 10) * 32;
        if (digit_offset != 0)
            Overlay(output, glyphs + digit_offset);
        digit_offset = (u16)Remainder(saved_number, 10) * 32;
        CallCopy(output + 32, glyphs + digit_offset, 32, *copy_cell);
    }
    QueueCopy32(NextRequest(), output, (void *)(0x06013900 + offset), 16);
}
