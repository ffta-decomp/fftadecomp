/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080412D0.c
 * Original SHA-256: 47dc4ba29fdbc494cfe4436fd1897f604cb367826c75e5fe625ddc95b2eb5f1a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x11];
    u8 row;
    u8 unknown_12[2];
} Cursor080412D0;

typedef struct {
    u8 unknown_00[0x78];
    u8 list[0x20];
    Cursor080412D0 cursor;
    u8 settings[0x14];
    u8 unknown_c0[0x0c];
} Slot080412D0;

typedef struct {
    u8 unknown_000[0x954];
    Slot080412D0 slots[1];
} State080412D0;

extern State080412D0 *g_state_03002810;
extern void func_08017FBC(void *, u32);
extern u16 func_08017B68(void *, u32);
extern void func_08017AF4(void *, u32, u32);
extern void func_08017FB0(Cursor080412D0 *, u8);
extern void func_08037DF0(u32, s32);
extern void func_08041BB0(u32, s16, void *);
extern void func_08017884(void *, u32, u32);

/* 0x080412D0..0x080413A0: 208 bytes, 88 instructions. */
void func_080412D0(u32 index, u8 option, u8 row, u8 refresh)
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
        func_08041BB0(index, selected, g_state_03002810->slots[index].list);
        func_08037DF0(index, selected);
        func_08017884(g_state_03002810->slots[index].list, option, 1);
        func_08017AF4(g_state_03002810->slots[index].list,
                      (s8)g_state_03002810->slots[index].cursor.row, 11);
    }
}
