/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0803FB50.c
 * Original SHA-256: 604bf0e0b26791a697aa875af0d78f08fc716f45881fcbc4f1585ab10e80d643
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x11];
    u8 row;
    u8 unknown_12[2];
} Cursor0803FB50;

typedef struct {
    u8 unknown_00[0x78];
    u8 list[0x20];
    Cursor0803FB50 cursor;
    u8 settings[0x14];
    u8 unknown_c0[0x0c];
} Slot0803FB50;

typedef struct {
    u8 unknown_000[0x954];
    Slot0803FB50 slots[1];
} State0803FB50;

extern State0803FB50 *g_state_03002810;
extern void func_08017FBC(void *, u32);
extern u16 func_08017B68(void *, u32);
extern void func_08017AF4(void *, u32, u32);
extern void func_08017FB0(Cursor0803FB50 *, u8);
extern void func_08037DF0(u32, s32);
extern void func_0803FF9C(s32, s16, u8 *);
extern void func_08017884(void *, u32, u32);

/* 0x0803FB50..0x0803FC20: 208 bytes, 88 instructions. */
void func_0803FB50(u32 index, u8 option, u8 row, u8 refresh)
{
    s8 selected;

    func_08017FBC(g_state_03002810->slots[index].settings, option);
    selected = row;
    func_08017B68(g_state_03002810->slots[index].list, selected);
    if (!refresh) {
        func_08017AF4(g_state_03002810->slots[index].list, selected, 11);
        func_08017FB0(&g_state_03002810->slots[index].cursor, (u8)selected);
        func_08037DF0(index, selected);
    } else {
        func_0803FF9C(index, selected, g_state_03002810->slots[index].list);
        func_08037DF0(index, selected);
        func_08017884(g_state_03002810->slots[index].list, option, 1);
        func_08017AF4(g_state_03002810->slots[index].list,
                      (s8)g_state_03002810->slots[index].cursor.row, 11);
    }
}
