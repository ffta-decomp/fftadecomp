/* Related upstream reuse/adaptation, not same-address upstream source.
 * https://github.com/shubshub/fftadecomp
 * commit aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080846B0.c
 * Git blob f2ceffd7ade328371890719cb98e51d1516cb16e, upstream contributors.
 * The proven 204B record/input/page source is adapted to the full original
 * asm/core_frontier_27_34/CoreScene34_00083C08.s. Target-specific preview,
 * direct commands, helper routes and snapshots follow that original ASM.
 */
#include "ffta.h"

/* Related-function layout/width base only; target is 08083C08/full936. */

typedef struct {
    u16 id;
    u16 flags;
    u8 unknown_04[8];
    u16 value;
    u8 kind;
    u8 unknown_0F;
    u8 preview_kind;
    u8 unknown_11[3];
} MenuEntry;

typedef struct {
    u8 unknown_00[0x18];
    MenuEntry *entries;
} EntryTable;

typedef struct {
    u8 unknown_00[0x16];
    u8 page_size;
    u8 unknown_17;
    u16 count;
    u16 offset;
    u8 unknown_1C[4];
} MenuList;

typedef struct {
    u8 unknown_00[0x11];
    u8 row;
    u8 unknown_12[2];
} MenuCursor;

typedef struct {
    u8 unknown_00[0x36];
    u8 cancel;
    u8 unknown_37;
    u16 value;
    u8 flag;
    u8 unknown_3B[3];
    u16 action;
    u16 selected_id;
    u8 unknown_42[6];
    EntryTable *primary;
    u8 panel[0x2C];
    MenuList list;
    MenuCursor cursor;
    u8 settings[0x14];
    u8 unknown_C0[8];
    EntryTable *secondary;
} MenuRecord;

typedef struct {
    u8 unknown_0000[0x42B];
    u8 delay;
    u8 unknown_042C[0x95D - 0x42C];
    u8 preview_enabled;
    u8 unknown_095E[0x2C88 - 0x95E];
    MenuRecord records[0];
} MenuState;

typedef struct {
    u16 held;
    u16 pressed;
    u16 repeated;
} InputState;

extern InputState data_03000000;
extern MenuState *data_03002818;
extern u16 func_08017B68(MenuList *list, u32 row);
extern u16 func_08017B50(MenuList *list);
extern u8 func_08017A90(MenuList *list, u16 direction);
extern void func_08080F68(MenuList *list, s8 row, u8 mode, u8 style);
extern void func_0807BCD8(u8 kind);
extern void func_08017E28(void *control);
extern void func_08141540(u16 song_id);
extern void func_080837AC(u32 index, u8 direction, s8 row, u8 refresh);

enum { MENU_SETTINGS_OFFSET = 0x2D34 };

u8 CoreScene34_00083C08(u32 index)
{
    MenuState *initial_root;
    register MenuState *entry_root asm("r3");
    register u32 delay asm("r6");
    u16 pressed;
    u8 old_row;
    u8 next;

    entry_root = data_03002818;
    /* Bind only the actual load result; later field calculations use a normal pointer. */
    asm("" : "+r"(entry_root));
    initial_root = entry_root;
    {
        register u32 raw_delay asm("r2");
        register u32 delay_offset asm("r1");
        register u8 *delay_address asm("r4");
        delay_offset = 0x42B;
        asm("" : "+r"(delay_offset));
        delay_address = (u8 *)initial_root + delay_offset;
        /* Actual byte load defines a zero-extended captured word in R2. */
        asm("ldrb %0, [%1]" : "=l"(raw_delay)
            : "l"(delay_address), "m"(*delay_address));
        delay = raw_delay;
        asm("" : "+r"(delay) : "r"(raw_delay));
        if (delay) {
            register u32 expired_delay asm("r0") = raw_delay - 1;
            asm("" : "+r"(expired_delay));
            *delay_address = expired_delay;
            return 6;
        }
    }
    pressed = data_03000000.pressed;
    if (pressed == 4) {
        register MenuList *confirm_list asm("r0");
        u8 *cursor_base;
        register u32 cursor_offset asm("r3");
        u16 resolved;
        register u8 *destination_base asm("r2");
        register MenuState *root_after_call asm("r1");
        EntryTable *primary;
        s32 selected;
        MenuEntry *entry_base;
        MenuEntry *selected_entry;
        u16 selected_value;
        u32 entry_address;

        /* Original real list-object argument: offset+parent, then its actual
         * 0x2D00 field base in R2; cursor uses the same saved record offset. */
        asm("add %0, %1, %2\n\tmov r2, #180\n\tlsl r2, r2, #6\n\tadd %0, %0, r2"
            : "=&l"(confirm_list) : "l"(index * 204), "l"(initial_root) : "r2", "cc");
        cursor_base = (u8 *)(index * 204 + (u32)initial_root);
        cursor_offset = 0x2D20;
        /* This actual cursor offset dies at the row load before the call. */
        asm("" : "+r"(cursor_offset) : "r"(confirm_list), "r"(cursor_base));
        resolved = func_08017B68(confirm_list,
            (s8)((MenuCursor *)(cursor_base + cursor_offset))->row);

        /* R2 is initialized to the real cell before the load, then becomes
         * the real destination base after that address is consumed. */
        destination_base = (u8 *)&data_03002818;
        asm("ldr %0, [%1]\n\tadd %1, %0, %2"
            : "=&l"(root_after_call), "+l"(destination_base)
            : "l"(index * 204), "m"(*(MenuState **)destination_base) : "cc");
        primary = root_after_call->records[index].primary;
        /* The low byte becomes a signed word before the entries load. */
        selected = (s8)resolved;
        entry_base = primary->entries;
        /* The index becomes a byte offset, then the derived entry address. */
        entry_address = selected * 20;
        entry_address += (u32)entry_base;
        selected_entry = (MenuEntry *)entry_address;

        selected_value = selected_entry->value;
        *(u16 *)(destination_base + 0x2CC0) = selected_value;
        if (selected_entry->value == 0) {
            func_08141540(106);
            return 6;
        }
        return 10;
    }
    else if (pressed == 1) {
        u32 action_base = (u32)initial_root + index * 204;
        register u32 action_field asm("r1") = 0x2CC6;
        /* Both are real values already live across the original field load. */
        asm("" : "+r"(action_field) : "r"(action_base));
        *(u16 *)(action_base + action_field) = pressed;
        return 6;
    }
    else if (pressed == 2) {
        goto action_word_r3;
    }
    else if (data_03000000.repeated == 128) {
        register u32 down_slot asm("r2");
        register u32 down_cursor_offset asm("r3");
        register u32 down_old_row asm("r9");
        register u32 cursor_address asm("r0");
        register u8 current_byte asm("r0");

        /* Actual original Down base: scratch R0 multiply, new R2 result.
         * Root R3 is consumed before the following cursor constant reuses it. */
        asm("mov r0, #204\n\tmul r0, %1\n\tadd %0, r0, %2"
            : "=&l"(down_slot) : "l"(index), "l"(initial_root) : "r0", "cc");
        /* Matching input defines the real constant; the actual address
         * input is computed before R3 is reused, without a new C owner. */
        asm("" : "=r" (down_cursor_offset)
            : "0" ((u32)0x2D20), "r" (down_slot));
        cursor_address = down_slot + down_cursor_offset;
        /* The two actual LDRB outputs are bytes. The address input and
         * current-byte output share R0 only after its last pointer use. */
        asm ("ldrb r3, [%2, #17]\n\tmov %0, r3\n\tldrb %1, [%2, #17]"
            : "=h"(down_old_row), "=r"(current_byte)
            : "r"(cursor_address), "m"(((MenuCursor *)cursor_address)->row) : "r3");
        {
            register s32 signed_row asm("r0") = (s8)current_byte;
            /* Native signed word exists before its actual +1 consumer. */
            asm("" : "+r"(signed_row));
            next = signed_row + 1;
        }
        if (data_03000000.held & 512) {
            register u32 page_field_offset asm("r1") = 0x2D16;
            register u32 page asm("r4");
            register u32 row_address asm("r0");
            u16 offset;
            u16 count;
            s16 row;
            register u16 *offset_address asm("r6");

            /* Original field-address producer, reused for count then row. */
            asm("" : "+r"(page_field_offset));
            page = *(u8 *)((u8 *)down_slot + page_field_offset);
            /* Input-only: actual loaded byte remains known zero-extended. */
            asm("" : : "r"(page));
            {
                register u32 offset_field asm("r3") = 0x2D1A;
                asm("" : "+r"(offset_field));
                offset_address = (u16 *)(down_slot + offset_field);
            }
            /* Real independent offset-word address survives until its stores. */
            asm("" : "+r"(offset_address));
            offset = *offset_address;
            page_field_offset += 2;
            asm("" : "+r"(page_field_offset));
            count = *(u16 *)((u8 *)down_slot + page_field_offset);
            page_field_offset += 25;
            asm("" : "+r"(page_field_offset));
            row_address = down_slot + page_field_offset;
            asm("" : "+r"(row_address));
            row = *(u8 *)row_address;

            if (offset + row < count - 1) {
                s32 page_end = offset + (s32)page;
                if (page_end < count) {
                    register s32 doubled_page asm("r0") = (s32)page << 1;
                    s32 double_end;
                    /* Actual word shift result R0, then offset addition. */
                    asm("" : "+r"(doubled_page));
                    double_end = offset + doubled_page;

                    if (double_end < count)
                        *offset_address = page_end;
                    else
                        *offset_address = page_end - (double_end - count);
                    func_08141540(109);
                    {
                        register MenuState **settings_cell asm("r1") = &data_03002818;
                        register u32 settings_base asm("r0") = 204;
                        register u32 settings_field asm("r2");
                        /* Actual index scaling, mutable root reload, and base ADD.
                         * The old cell address dies at this original LDR. */
                        asm("mul %0, %2\n\tldr %1, [%1]\n\tadd %0, %0, %1"
                            : "+l"(settings_base), "+l"(settings_cell)
                            : "l"(index), "m"(*settings_cell) : "cc");
                        settings_field = MENU_SETTINGS_OFFSET;
                        asm("add %0, %0, %1" : "+l"(settings_base)
                            : "l"(settings_field) : "cc");
                        func_08017E28((u8 *)settings_base);
                    }
                    return 4;
                } else {
                    if (page > count)
                        next = count - 1;
                    else {
                        register u32 last_row asm("r0") = page - 1;
                        asm("" : "+r"(last_row));
                        next = last_row;
                    }
                }
            }
        }
        {
            register MenuState *preview_root asm("r3") = data_03002818;
            /* Actual loaded root word, only until these pre-call field uses. */
            asm("" : : "r"(preview_root));
            if (preview_root->preview_enabled) {
                EntryTable *table = preview_root->records[index].secondary;
                u16 selected = func_08017B68(&preview_root->records[index].list,
                    (s8)next);

                func_0807BCD8(table->entries[selected].preview_kind);
            }
        }
        if ((s8)next < func_08017B50(&data_03002818->records[index].list)) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)down_old_row, 12, 11);
            func_080837AC(index, 128, (s8)next, 0);
        } else if (func_08017A90(&data_03002818->records[index].list, 128)) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)down_old_row, 12, 11);
            func_080837AC(index, 128, (s8)next, 1);
            return 7;
        }
    } else if (data_03000000.repeated == 64) {
        u32 up_next;
        s32 up_next_working;
        s8 up_signed_row;
        register u32 up_slot asm("r3") = (u32)initial_root;
        register u32 up_cursor_offset asm("r2");
        register u32 up_cursor_address asm("r0");
        register u32 up_old_row asm("r9");
        register u8 up_current_byte asm("r0");

        /* Original Up destructively updates the parent R3, unlike Down R2. */
        asm("mov r0, #204\n\tmul r0, %1\n\tadd %0, r0, %0"
            : "+l"(up_slot) : "l"(index) : "r0", "cc");
        asm("" : "=r"(up_cursor_offset) : "0"((u32)0x2D20), "r"(up_slot));
        up_cursor_address = up_slot + up_cursor_offset;
        asm("ldrb r2, [%2, #17]\n\tmov %0, r2\n\tldrb %1, [%2, #17]"
            : "=h"(up_old_row), "=r"(up_current_byte)
            : "r"(up_cursor_address), "m"(((MenuCursor *)up_cursor_address)->row) : "r2");
        {
            register s32 signed_row asm("r0") = (s8)up_current_byte;
            asm("" : "+r"(signed_row));
            up_next = (u8)(signed_row - 1);
        }
        if (data_03000000.held & 512) {
            register u32 up_field_offset asm("r2");
            register u32 up_row_address asm("r0");
            u16 page = *(u8 *)(up_slot + 0x2D16);
            u16 *up_offset_address;
            u16 offset;
            u16 cursor;

            up_field_offset = 0x2D1A;
            asm("" : "+r"(up_field_offset));
            up_offset_address = (u16 *)(up_slot + up_field_offset);
            offset = *up_offset_address;
            up_field_offset += 23;
            asm("" : "+r"(up_field_offset));
            up_row_address = up_slot + up_field_offset;
            asm("" : "+r"(up_row_address));
            cursor = *(u8 *)up_row_address;

            if (offset == 0) {
                if (cursor != 0) {
                    register u32 zero_row asm("r3") = 0;
                    /* Actual zero word is the input to the original high move.
                     * This instruction defines the real up_next byte, not a dummy. */
                    asm("mov %0, %1" : "=h"(up_next) : "l"(zero_row));
                }
            } else {
                if (offset - page >= 0)
                    *up_offset_address = offset - page;
                else
                    *up_offset_address = delay;
                func_08141540(109);
                {
                        register MenuState **settings_cell asm("r1") = &data_03002818;
                        register u32 settings_base asm("r0") = 204;
                        register u32 settings_field asm("r1");
                        /* Actual index scaling, mutable root reload, and base ADD.
                         * The old cell address dies at this original LDR. */
                        asm("mul %0, %2\n\tldr %1, [%1]\n\tadd %0, %0, %1"
                            : "+l"(settings_base), "+l"(settings_cell)
                            : "l"(index), "m"(*settings_cell) : "cc");
                        settings_field = MENU_SETTINGS_OFFSET;
                        asm("add %0, %0, %1" : "+l"(settings_base)
                            : "l"(settings_field) : "cc");
                        func_08017E28((u8 *)settings_base);
                    }
                return 4;
            }
        }
        {
            register MenuState *preview_root asm("r3") = data_03002818;
            register u32 preview_flag_offset asm("r2");
            /* Separate true Up loaded-root lifetime; later reads remain fresh. */
            asm("" : : "r"(preview_root));
            preview_flag_offset = 0x95D;
            asm("" : "+r"(preview_flag_offset));
            {
                u8 preview_flag;
                register u8 *preview_flag_address asm("r0") =
                    (u8 *)preview_root + preview_flag_offset;
                /* The real address dies at this ordinary single byte read. */
                asm("" : "+r"(preview_flag_address));
                preview_flag = *preview_flag_address;
                /* Original byte-to-word producer: consume actual high word,
                 * R1 is a scratch, and the shifted word survives only preview. */
                asm("mov r1, %1\n\tlsl %0, r1, #24"
                    : "=l"(up_next_working) : "h"(up_next) : "r1", "cc");
                if (preview_flag) {
                EntryTable *table = preview_root->records[index].secondary;
                u16 selected = func_08017B68(&preview_root->records[index].list,
                    (up_next_working >> 24));

                func_0807BCD8(table->entries[selected].preview_kind);
                }
            }
        }
        up_signed_row = up_next_working >> 24;
        if (up_signed_row >= 0) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)up_old_row, 12, 11);
            func_080837AC(index, 64, up_signed_row, 0);
        } else if (func_08017A90(&data_03002818->records[index].list, 64)) {
            func_08141540(109);
            func_08080F68(&data_03002818->records[index].list, (s8)up_old_row, 12, 11);
            func_080837AC(index, 64, up_signed_row, 1);
            return 7;
        }
    } else if (pressed == 32) {
        register u32 action_base asm("r0") = (u32)initial_root + index * 204;
        register u32 action_field asm("r1") = 0x2CC6;
        asm("add %0, %0, %1" : "+l"(action_base) : "l"(action_field) : "cc");
        *(u16 *)action_base = pressed;
    } else if (pressed == 16) {
action_word_r3:
        {
            u32 action_base = (u32)initial_root + index * 204;
            register u32 action_field asm("r3") = 0x2CC6;
            /* Original command2 branch joins this actual command16 producer. */
            asm("" : "+r"(action_field) : "r"(action_base));
            *(u16 *)(action_base + action_field) = pressed;
        }
    }
    return 6;
}

