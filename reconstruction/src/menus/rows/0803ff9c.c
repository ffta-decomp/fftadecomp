/* Continuation of the retained menu-row controller source.
 * Shared record views adapted from src/engine/08041bb0.c:
 * shubshub/fftadecomp ce9961e68f9b1895829cf0e982d911f5959c1cd2,
 * src/08041BB0.c, Git blob 623d98018c2ac19b40843234e15b65960d9b60e1.
 * Only shared physical fields/ABI are reused; this is not that function body.
 * Existing [1] tail-prefix convention asserts no runtime owner capacity.
 */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h"

typedef struct {
    u16 unknown_00;
    u16 disabled;
    u8 unknown_04[4];
    const u8 *text;
    u8 unknown_0c[8];
} MenuRowEntry;
typedef struct {
    u8 unknown_00[24];
    MenuRowEntry *entries;
} MenuRowText;
typedef struct {
    u8 unknown_00[8];
    u8 flags;
} MenuRowFlags;
typedef struct {
    u8 unknown_00[16];
    u8 *tiles;
    u8 unknown_14[28];
    u16 display_id;
    u8 unknown_32[22];
    MenuRowFlags *flags;
    u8 unknown_4c[44];
    u8 list[72];
    u8 unknown_c0[8];
    MenuRowText *text;
} MenuRowRecord;
typedef struct {
    u8 unknown_000[0x954];
    MenuRowRecord records[1];
    u8 unknown_a20[0x22c];
    u8 text_state[1];
} MenuRowState;
typedef struct {
    u8 unknown_00[28];
    u16 *tiles;
    u8 unknown_20[22];
    s8 stride;
    u8 unknown_37[18];
    u8 row;
    s8 width;
    u8 circular_rows;
} MenuRowDisplay;
extern MenuRowState *NativeMenuRowRoot;
extern MenuRowDisplay NativeMenuRowDisplays[];
extern u32 NativeRowOffset(void *,s8,u16) asm("RetailCall_08037f40");
extern u32 NativeRowSelection(void *,u32) asm("RetailCall_08017b68");
extern void NativeRowFastFill(const void *,void *,u32) asm("RetailCall_08141868");
extern s32 NativeRowRemainder(s32,s32) asm("RetailCall_08142950");
extern u32 NativeRowText(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");

void RedrawNativeMenuRow(u32 slot,s8 row) asm("CoreRegion_0003FF9C");
void RedrawNativeMenuRow(u32 slot,s8 row)
{
    u8 *destination;
    MenuRowText *text;
    u32 display_id;
    MenuRowDisplay *display;
    s8 *row_width;
    u16 width;
    u16 row_offset;
    u32 zero;
    u32 selected;
    u8 flags;
    MenuRowEntry *entry;
    MenuRowEntry *entries;
    const u8 *string;
    MenuRowFlags *current_flags;
    register u32 marker_mask asm("r1");

    text=NativeMenuRowRoot->records[slot].text;
    display_id=NativeMenuRowRoot->records[slot].display_id;
    display=NativeMenuRowDisplays+display_id;
    row_width=&display->width;
    width=*row_width;
    row_offset=NativeRowOffset(NativeMenuRowRoot->records[slot].list,row,width);
    destination=NativeMenuRowRoot->records[slot].tiles+((u32)row_offset<<5);
    zero=0;
    NativeRowFastFill(&zero,destination,0x01000000|((u32)width<<4));
    selected=(u16)NativeRowSelection(NativeMenuRowRoot->records[slot].list,row);
    current_flags=NativeMenuRowRoot->records[slot].flags;
    marker_mask=128;
    /* Original mask is formed after the pointer and before its byte load. */
    asm("" : "+r"(marker_mask) : "r"(current_flags));
    flags=current_flags->flags;
    if(flags&marker_mask) {
        if(flags&8) {
            u8 *base=(u8*)NativeMenuRowDisplays[display_id].tiles+
                     (2**row_width+2);
            s8 *stride=&display->stride;
            s32 step=*stride;
            u8 *first=base+(((s8)display->row+1)*step)*2;
            s32 remainder;
            register s32 byte_displacement asm("r0");
            register u8 *cursor asm("r1");
            step*=2;
            remainder=NativeRowRemainder(selected,(s8)display->circular_rows>>1);
            byte_displacement=2*(remainder*step);
            /* Keep the real return-derived byte product until address formation. */
            asm("" : "+r"(byte_displacement));
            cursor=first+byte_displacement;
            /* Actual final cursor is computed after the call, before stores. */
            asm("" : "+r"(cursor));
            *(u16*)cursor=0xD00B;
            *(u16*)(cursor+2**stride)=0xD00C;
        } else {
            u16 **map_address=&NativeMenuRowDisplays[display_id].tiles;
            s8 *stride=&display->stride;
            register s32 step asm("r5")=*stride;
            s32 offset;
            u8 *first;
            s32 remainder;
            register s32 byte_displacement asm("r0");
            register u8 *cursor asm("r1");

            /* Native else-arm signed stride remains R5 through doubling/modulo.
             * The initialized actual value is callee-preserved; base stays R4. */
            asm("" : "+r"(step));
            offset=(((s8)display->row+1)*step)*2;
            first=(u8*)*map_address+offset;
            step*=2;
            remainder=NativeRowRemainder(selected,(s8)display->circular_rows>>1);
            byte_displacement=2*(remainder*step);
            /* Keep the real return-derived byte product until address formation. */
            asm("" : "+r"(byte_displacement));
            cursor=first+byte_displacement;
            /* Actual final cursor is computed after the call, before stores. */
            asm("" : "+r"(cursor));
            *(u16*)cursor=0xD00B;
            *(u16*)(cursor+2**stride)=0xD00C;
        }
    }
    entries=text->entries;
    /* Preserve the original scaled byte offset as the first ADD operand. */
    entry=(MenuRowEntry *)((selected*sizeof(*entries))+(u32)entries);
    string=entry->text;
    if(entry->disabled==0)
        NativeRowText(NativeMenuRowRoot->text_state,(u32)destination,string,1,1);
    else
        NativeRowText(NativeMenuRowRoot->text_state,(u32)destination,string,0,1);
}
