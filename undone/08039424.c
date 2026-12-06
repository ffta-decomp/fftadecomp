#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/08039424.c; SHA256 70309fc341b0ee71fa3aaf2b144e410ede7249c63fdafe8aba5ba4268b6eee2f; original notices retained. */

/* Complete target: [0x08039424, 0x08039D1A), 2294 bytes, 892 instructions. */

/* Byte 0 as src/0803BAE8.c declares it. */
typedef struct {
    u8 unknown_00 : 5;
    u8 flag_20 : 1;
    u8 flag_40 : 1;
    u8 unknown_07 : 1;
    u8 unknown_01[0x19];
    u8 count;
} MenuWindow08039424;

/* The twenty records at +0x4E0, as src/0803920C.c lays them out. */
typedef struct {
    u8 id;
    u8 kind;
    u8 unknown_02[2];
    const u8 *first;
    const u8 *second;
    u16 first_tile;
    u16 second_tile;
} Record08039424;

/* The seven row styles at +0xEDC, as src/0803920C.c names them. */
typedef struct {
    u8 mode;
    u8 y;
    u8 unknown_02[2];
} Style08039424;

/* As src/080445DC.c declares it. */
typedef struct {
    u8 unknown_00[3];
    u8 slot;
    u8 unknown_04[5];
    u8 details[0x2B];
} MenuEntry08039424;

typedef struct {
    u8 unknown_00[3];
    u8 state;
    u8 unknown_04[0xC8];
} MenuSlot08039424;

typedef struct {
    void *owner;
    MenuWindow08039424 *window;
    u8 unknown_008[0x88];
    u16 *first_resource;
    u16 *second_resource;
    u8 unknown_098[0x4B5 - 0x98];
    u8 field_4B5;
    u8 unknown_4B6[2];
    u8 active[6];
    u8 markers[6];
    u8 unknown_4C4[0x4DC - 0x4C4];
    u8 first;
    u8 count;
    u8 row;
    u8 enabled;
    Record08039424 records[20];
    u8 unknown_620[0x7B8 - 0x620];
    MenuEntry08039424 entries[1];
    u8 unknown_7EC[0x984 - 0x7EC];
    MenuSlot08039424 slots[3];
    u8 unknown_BE8[0xEDC - 0xBE8];
    Style08039424 styles[7];
    u8 unknown_EF8[0xF1C - 0xEF8];
    u8 visible;
    u8 field_F1D;
    u8 unknown_F1E;
    u8 selection;
    u8 displayed_selection;
    u8 field_F21;
} MenuContext08039424;

/* The 0x4C-byte renderer entry, as src/0803BAE8.c declares it. */
typedef struct {
    u8 busy;
    u8 field_01;
    u8 mode : 3;
    u8 unknown_02 : 5;
    u8 unknown_03[2];
    u8 status;
    u8 unknown_06[8];
    u16 border_tile;
    u8 unknown_10[0x24];
    u8 x;
    u8 y;
    u8 unknown_36[0x12];
    u8 field_48;
    u8 field_49;
    u8 field_4A;
    u8 field_4B;
} TileWindow08039424;

typedef struct {
    u8 unknown_00[0x10];
    u16 *tiles;
} TileStorage08039424;

/* As src/0803938C.c declares it. */
typedef struct {
    u16 held;
    u16 pressed;
    u16 repeated;
} KeyState08039424;

/* The row byte as src/0802DA00.c names it, and the byte at 0x2FBB that
 * src/08035E04.c reads.  Its address is invariant in the record loop, and
 * the ROM loads it whole from one pool word (0x08039738). */
typedef struct {
    u8 unknown_0000[0x1F6A];
    u8 row;
    u8 unknown_1F6B[0x2FBB - 0x1F6B];
    u8 field_2FBB;
} GlobalState08039424;

/* As src/0813522C.c declares it. */
typedef struct {
    u8 unknown_00;
    u8 linked_index;
    u8 unknown_02[14];
} Info08039424;

extern MenuContext08039424 *g_state_03002810;
extern TileWindow08039424 data_030009E0[];
extern TileStorage08039424 data_03002740;
extern KeyState08039424 data_03000000;
extern GlobalState08039424 g_state_02000000;
extern u8 data_030027A4;
extern u8 data_02003CB0[];
extern u8 data_03000990[];
extern u8 data_030008B0[];
extern u8 data_06009960[];
extern const u16 data_08955EB8[];
extern const u16 data_08955F24[];
extern const u16 g_table_08528E1C[][20];
extern const Info08039424 g_table_08528F34[];

extern void func_08031674(void);
extern void func_08141540(u16 song_id);
extern TileWindow08039424 *func_0808A268(u32 index, u8 mode,
    u16 *first_resource, u16 *second_resource, u16 *first_tiles,
    u16 *second_tiles, u16 *first_output, u16 *second_output,
    u8 x, u8 y, u8 width, u8 height,
    u8 source_x, u8 source_y, u8 source_width, u8 source_height,
    u8 stride, u8 rows);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern u16 *func_0808B8E4(u32 index, u32 plane, s32 x, s32 y);
extern void func_080355E4(const u16 *source, u16 *destination, u32 height,
                          u16 width, u16 stride, u16 offset);
extern void func_080391C0(u32 index, u16 tile);
extern const u8 *func_080CB4E0(u32 identifier);
/* The second argument is the window's count - 1 left in r1 unnarrowed by
 * the comparison before the call (0x08039666-0x08039674). */
extern u8 func_0804BB5C(u8 slot, s32 last, u8 *details);
extern void func_0803920C(void);
extern void func_08038DCC(void);
extern void func_08038ECC(void);
extern u32 func_0808A604(u32 renderer, u16 command);
extern u32 func_0803938C(u32 index, Style08039424 *styles, u32 arg2,
                         u32 flags);
extern void func_08003398(void);
extern void func_08019AE4(void *context, u16 value, void *first, void *second,
                          u16 field);
extern void func_08013428(s16 value);
extern u16 func_08011860(void);
extern void func_08031714(void);
extern void func_080358B0(u32 enabled);

void func_08039424(u32 index)
{
    switch (g_state_03002810->slots[index].state) {
    case 0: {
        u16 clear;
        s32 i;
        s32 j;
        s32 k;
        s32 line;
        s32 slot;
        u16 id;
        u8 found;
        s32 count;

        func_08031674();
        func_08141540(0x65);
        g_state_03002810->markers[index] = 0;
        g_state_03002810->window->flag_20 = 0;
        data_030009E0[3].mode = 6;
        func_0808A268(4, 12, g_state_03002810->second_resource,
            g_state_03002810->first_resource, data_03002740.tiles,
            data_03002740.tiles + 0x1CB, 0, 0, 2, 2, 27, 17, 2, 2, 27, 17,
            27, 17);
        data_030009E0[4].x = 2;
        data_030009E0[4].y = 2;
        data_030009E0[4].border_tile = 0xE7;
        data_030009E0[4].field_01 = 0;
        data_030009E0[4].field_48 = 1;
        data_030009E0[4].field_49 = 1;
        data_030009E0[4].field_4A = 14;
        data_030009E0[4].field_4B = 14;
        clear = 0;
        func_0814186C(&clear, data_06009960, 0x01001880);
        func_080355E4(data_08955EB8, func_0808B8E4(4, 1, 0, 0), 2, 27, 27,
                      0x56);
        func_080355E4(data_08955F24, func_0808B8E4(4, 1, 0, 16), 1, 27, 27,
                      0x56);
        func_080391C0(4, 0xCB);
        g_state_03002810->first = 0;
        g_state_03002810->enabled = 0;
        g_state_03002810->row = g_state_02000000.row;
        for (i = 0; i < 20; i++) {
            slot = (i + (g_state_02000000.field_2FBB - 1)) % 20;
            g_state_03002810->records[i].kind = 0;
            id = g_table_08528E1C[g_state_03002810->row][slot];
            g_state_03002810->records[i].id = id;
            g_state_03002810->records[i].first_tile = id + 0x4B8;
            g_state_03002810->records[i].first = func_080CB4E0(id);
            g_state_03002810->records[i].second =
                func_080CB4E0(g_table_08528F34[id].linked_index);
            g_state_03002810->records[i].second_tile = id + 0x5BE;
        }
        if (g_state_03002810->window->count) {
            if (g_state_03002810->entries[0].slot
                != g_state_03002810->window->count - 1) {
                found = func_0804BB5C(g_state_03002810->entries[0].slot,
                                      g_state_03002810->window->count - 1,
                                      g_state_03002810->entries[0].details);
                if (found < 20) {
                    for (j = 0; j < g_state_03002810->count; j++)
                        g_state_03002810->records[j].kind = 2;
                    for (j = 0; j < g_state_03002810->count; j++)
                        g_state_03002810->records[(found + j) % 20].kind++;
                    g_state_03002810->first = found % 20;
                } else {
                    for (j = 0; j < g_state_03002810->count; j++)
                        g_state_03002810->records[(found + j) % 20].kind++;
                    g_state_03002810->first = found % 20;
                }
                func_0803920C();
            } else {
                for (k = 0; k < g_state_03002810->count; k++)
                    g_state_03002810->records[k].kind = 2;
                func_0803920C();
            }
        } else {
            for (k = 0; k < g_state_03002810->count; k++)
                g_state_03002810->records[k].kind = 2;
            func_0803920C();
        }
        count = 7;
        for (line = 0; line < count; line++) {
            g_state_03002810->styles[line].mode = 0;
            g_state_03002810->styles[line].y = line * 16 + 0x24;
        }
        g_state_03002810->visible = count - g_state_03002810->count + 1;
        g_state_03002810->field_F1D = 0;
        g_state_03002810->selection = 0;
        g_state_03002810->displayed_selection = 0xFF;
        g_state_03002810->field_F21 = 0;
        func_08038DCC();
        func_08038ECC();
        data_030009E0[2].mode = 6;
        data_030009E0[4].status = 2;
        func_0808A604(4, 11);
        g_state_03002810->slots[index].state = 2;
        break;
    }
    case 2:
        if (data_030009E0[2].mode == 0 && data_030009E0[4].busy == 0) {
            func_08141540(0x74);
            g_state_03002810->slots[index].state = 1;
        }
        break;
    case 1: {
        u32 result;
        s32 i;
        s32 count;
        u8 palette;

        g_state_03002810->field_F21 = 11;
        result = func_0803938C(4, g_state_03002810->styles, 0, 1);
        if (!(data_03000000.held & 0xC0) && (data_03000000.repeated & 0x30)) {
            count = 7;
            func_08141540(0x6D);
            if (g_state_03002810->enabled) {
                g_state_03002810->enabled = 0;
                for (i = 0; i < count; i++)
                    g_state_03002810->styles[i].mode = 0;
            } else {
                g_state_03002810->enabled = 1;
                /* The ROM sets 0x60 before the loop's i = 0 (0x080399AC,
                 * 0x080399B0) and 0x70 after it, as the loop's invariant
                 * (0x080399B2): a palette set ahead of the loop, and the
                 * next one computed inside it. */
                palette = 0x60;
                for (i = 0; i < count; i++) {
                    if (g_state_03002810->records[(i + g_state_03002810->first) % 20].kind <= 1)
                        g_state_03002810->styles[i].mode = palette;
                    else
                        g_state_03002810->styles[i].mode = palette + 0x10;
                }
            }
            break;
        }
        if (result) {
            if (g_state_03002810->selection >= g_state_03002810->visible - 1) {
                if (data_03000000.repeated & 0x80) {
                    if (g_state_03002810->first < 19)
                        g_state_03002810->first++;
                    else
                        g_state_03002810->first = 0;
                    func_08141540(0x74);
                    func_0803920C();
                    func_08003398();
                    func_08038DCC();
                    func_08038ECC();
                    func_0808A604(4, 2);
                    break;
                }
            } else if (g_state_03002810->selection == 0
                       && g_state_03002810->displayed_selection == 0
                       && (data_03000000.repeated & 0x40)) {
                if (g_state_03002810->first == 0)
                    g_state_03002810->first = 19;
                else
                    g_state_03002810->first--;
                func_08141540(0x74);
                func_0803920C();
                func_08003398();
                func_08038DCC();
                func_08038ECC();
                func_0808A604(4, 2);
                break;
            }
        } else if (data_03000000.repeated & 0xC0) {
            func_08141540(0x6D);
            func_08038ECC();
            func_0808A604(4, 2);
            break;
        }
        if (data_030009E0[4].busy == 0) {
            if (data_03000000.pressed & 3) {
                if (data_03000000.pressed & 1)
                    func_08141540(0x64);
                else
                    func_08141540(0x69);
                g_state_03002810->field_F21 = 0;
                g_state_03002810->slots[index].state = 0xFD;
                data_030009E0[4].status = 3;
                func_0808A604(4, 12);
                break;
            }
            if (data_03000000.pressed & 4) {
                g_state_03002810->field_F21 &= ~2;
                g_state_03002810->slots[index].state = 3;
                break;
            }
        }
        func_0808A604(4, 2);
        break;
    }
    case 3: {
        u16 tile;

        g_state_03002810->field_4B5 = data_030027A4;
        if (g_state_03002810->enabled == 0)
            tile = g_state_03002810->records[(g_state_03002810->first + g_state_03002810->selection) % 20].first_tile;
        else
            tile = g_state_03002810->records[(g_state_03002810->first + g_state_03002810->selection) % 20].second_tile;
        if (g_state_03002810->selection < 4)
            func_08019AE4(data_02003CB0, tile, data_03000990, data_030008B0, 12);
        else
            func_08019AE4(data_02003CB0, tile, data_03000990, data_030008B0, 4);
        func_08013428(-0x120);
        g_state_03002810->slots[index].state = 4;
        func_0808A604(4, 2);
        break;
    }
    case 4:
        if (func_08011860())
            g_state_03002810->slots[index].state = 1;
        break;
    case 5: /* empty: the compare tree tests 5 and exits (0x08039472-0x08039476) */
        break;
    case 0xFD:
        if (data_030009E0[4].busy == 0) {
            g_state_03002810->window->flag_20 = 1;
            data_030009E0[3].mode = 5;
            data_030009E0[2].mode = 5;
            g_state_03002810->slots[index].state = 0xFF;
        }
        break;
    case 0xFF:
        func_08031714();
        func_080358B0(1);
        g_state_03002810->active[index] = 0;
        break;
    }
}
