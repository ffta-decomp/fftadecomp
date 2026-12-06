#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/080447B4/080447B4.c; original notices retained, no additional license grant. */

/* Complete target: [0x080447B4, 0x08044D90), 1500 bytes, 664 instructions,
 * with the five-entry jump table at 0x080447D8 and its literal pools.
 */

/* The 0x34-byte entry of src/080445DC.c; choice, value, next, status and
 * details are named as func_08044E44 uses them. */
struct MenuEntry {
    u16 active : 1;
    u16 pending : 1;
    u16 changed : 1;
    u16 mode : 3;
    u16 type : 4;
    u16 unknown_0a : 3;
    u16 option : 1;
    u16 unknown_0e : 2;
    u8 unknown_02;
    u8 slot;
    u8 choice;
    u8 target;
    u8 value;
    u8 next;
    u8 status;
    u8 details[0x2B];
};

struct Item;

/* items and count are named as src/08049ED0.c names them, state as
 * src/08044158.c does. */
struct Panel {
    u8 unknown_00;
    u8 unknown_01_0 : 1;
    u8 unknown_01_1 : 1;
    u8 unknown_01_2 : 6;
    u8 unknown_02[0x1E];
    u16 unknown_20;
    u16 unknown_22;
    struct Item *items[16];
    u8 unknown_64[8];
    u8 buffer[0x1F];
    u8 unknown_8B;
    u8 unknown_8C[2];
    u8 state : 3;
    u8 unknown_8E_3 : 1;
    u8 unknown_8E_4 : 1;
    u8 unknown_8E_5 : 3;
    u8 unknown_8F[0x15];
    u16 unknown_A4;
    u8 unknown_A6[3];
    u8 unknown_A9;
    u8 unknown_AA;
    u8 unknown_AB;
    u8 count;
};

struct MenuContext {
    void *unknown_000;
    struct Panel *panel;
    u8 unknown_008[0x7B0];
    struct MenuEntry entries[8];
};

struct GameState {
    u8 unknown_00[0x11];
    u8 flags;
};

extern struct MenuContext *g_state_03002810;
extern struct GameState g_state_02000000;
extern u8 data_0201F4E8;
extern u8 data_0201F4E9;

extern u8 func_0804BB5C(u8 slot, u8 resource, u8 *details);
extern u8 func_0804BB10(u8 index, u8 key);
extern void func_08044E44(u8 index);
extern u8 func_08045260(u8 index);
extern void func_0804409C(void);
extern void func_080360F8(void);
extern void func_08035D00(s32 mode);
extern u8 func_080CFAD4(u8 *output, u8 clear_count);
extern void func_080D2E60(void);
extern u8 func_08036350(u8 value);
extern u32 func_080D17C4(u32 filter, u8 selection, u8 *kind_out);
extern u32 func_080D1C94(struct Item **items, u32 limit, u8 advance);
extern void func_08035F8C(void);
extern u32 func_08044158(u32 mode);
extern void func_08141540(u16 song_id);

/* Phase 3 counts calls in data_0201F4E8 and resumes at the phase kept in
 * data_0201F4E9; both bytes are referenced only from this function. */
void func_080447B4(void *task, u8 *phase)
{
    struct Item *items[16];
    u8 kind;
    u8 i;
    u8 j;
    u8 direction;
    u8 other;
    u8 done;
    s32 k;

    switch (*phase) {
    case 0:
        g_state_03002810->entries[0].value = func_0804BB5C(
            g_state_03002810->entries[0].slot,
            g_state_03002810->entries[0].target,
            g_state_03002810->entries[0].details);
        if (g_state_03002810->entries[0].value == 0) {
            *phase = 4;
            break;
        }
        g_state_03002810->entries[0].next = 0;
        for (i = 0; i <= 5; i++) {
            if (g_state_03002810->entries[i + 1].type == 2 ||
                g_state_03002810->entries[i + 1].type == 4) {
                g_state_03002810->entries[i + 1].value = func_0804BB5C(
                    g_state_03002810->entries[i + 1].slot,
                    g_state_03002810->entries[i + 1].target,
                    g_state_03002810->entries[i + 1].details);
                g_state_03002810->entries[i + 1].next = 0;
            }
        }
        *phase = 1;
        break;
    case 1:
        g_state_03002810->entries[0].status = 0;
        g_state_03002810->entries[0].choice =
            g_state_03002810->entries[0].details[g_state_03002810->entries[0].next + 1];
        for (i = 0; i <= 5; i++) {
            if (g_state_03002810->entries[i + 1].active)
                func_08044E44(i + 1);
        }
        for (i = 0; i <= 5; i++) {
            if (g_state_03002810->entries[i + 1].type == 0 ||
                !g_state_03002810->entries[i + 1].active)
                g_state_03002810->entries[i + 1].status = 0xFF;
        }
        direction = func_0804BB10(g_state_03002810->entries[0].slot,
                                  g_state_03002810->entries[0].choice) - 1;
        for (i = 0; i <= 5; i++) {
            if (g_state_03002810->entries[i + 1].active &&
                g_state_03002810->entries[i + 1].status != 0xFF) {
                other = func_0804BB10(g_state_03002810->entries[i + 1].slot,
                                      g_state_03002810->entries[i + 1].choice) - 1;
                if (direction == other)
                    g_state_03002810->entries[i + 1].status = 0xFF;
            }
        }
        for (i = 0; i <= 5; i++) {
            if (g_state_03002810->entries[i + 1].status != 0xFF) {
                for (j = i + 1; j <= 5; j++) {
                    /* The ROM tests entry i + 1 again here, not entry j + 1
                     * (ldrb at 0x08044A00 from the outer row offset in r7,
                     * cmp/beq at 0x08044A04).  The result is the same either
                     * way: only later entries are written in this loop. */
                    if (g_state_03002810->entries[i + 1].status != 0xFF &&
                        g_state_03002810->entries[i + 1].choice ==
                        g_state_03002810->entries[j + 1].choice)
                        g_state_03002810->entries[j + 1].status = 0xFF;
                }
            }
        }
        for (i = 0; i <= 5; i++) {
            if (g_state_03002810->entries[i + 1].active &&
                g_state_03002810->entries[i + 1].status == 0xFF) {
                for (j = 0; j <= 5; j++) {
                    if (g_state_03002810->entries[j + 1].status != 0xFF && i != j &&
                        g_state_03002810->entries[i + 1].slot ==
                        g_state_03002810->entries[j + 1].choice) {
                        g_state_03002810->entries[j + 1].status = 0xFF;
                        /* Restarts the outer loop: the 0xFF just stored goes
                         * to i as well (mov r8, r0 at 0x08044AA4) and the
                         * increment at 0x08044AC6 wraps it to 0. */
                        i = 0xFF;
                        break;
                    }
                }
            }
        }
        *phase = 2;
        break;
    case 2:
        done = func_08045260(0) != 0;
        for (i = 0; i <= 5; i++) {
            if (g_state_03002810->entries[i + 1].status != 0xFF) {
                func_08045260(i + 1);
                done = 0;
            }
        }
        if (!done)
            break;
        func_0804409C();
        func_080360F8();
        func_08035D00(0);
        g_state_03002810->panel->unknown_AB = g_state_03002810->entries[0].slot + 1;
        g_state_03002810->panel->unknown_8B =
            func_080CFAD4(g_state_03002810->panel->buffer, 0x1F);
        /* The local array is cleared and never read: the ROM keeps the
         * sixteen stores (stm r4!, {r2} at 0x08044B64, r4 = sp) in a 0x40-byte
         * frame area nothing else touches. */
        for (k = 0; k <= 15; k++) {
            g_state_03002810->panel->items[k] = 0;
            items[k] = 0;
        }
        func_080D2E60();
        g_state_03002810->panel->unknown_A4 = func_080D17C4(
            func_08036350(g_state_03002810->panel->unknown_AB),
            g_state_03002810->panel->unknown_AB, &kind);
        /* Both arms that record the kind store the byte loaded at 0x08044B98
         * (strb r3 at 0x08044BA2 and 0x08044BDC). */
        if (kind == 1) {
            g_state_03002810->panel->unknown_A9 = kind;
            g_state_03002810->panel->unknown_20 = g_state_03002810->panel->unknown_A4;
            g_state_03002810->panel->unknown_22 = 0xFFFF;
            g_state_03002810->panel->unknown_A4 = 0xD3;
        } else if (g_state_03002810->panel->unknown_A4 != 0) {
            g_state_03002810->panel->unknown_A9 = kind;
        } else {
            g_state_03002810->panel->count =
                func_080D1C94(g_state_03002810->panel->items, 16, 1);
            func_08035F8C();
            if (g_state_03002810->panel->count != 0) {
                g_state_03002810->panel->state = 3;
            } else {
                g_state_03002810->panel->unknown_A9 = 0;
                func_08044158(0);
            }
        }
        g_state_03002810->panel->unknown_AA = 0;
        for (k = 0; k <= 5; k++) {
            if (g_state_03002810->entries[k + 1].active &&
                g_state_03002810->entries[k + 1].slot == g_state_03002810->entries[0].slot)
                g_state_03002810->panel->unknown_AA = k + 1;
        }
        if (!(g_state_02000000.flags & 1) && kind == 0 &&
            g_state_03002810->panel->unknown_A4 == 0) {
            if (func_08036350(g_state_03002810->entries[0].slot + 1) == 0x1E) {
                g_state_03002810->panel->unknown_8E_4 = 1;
                g_state_03002810->panel->unknown_01_1 = 1;
                func_08141540(0x68);
            } else {
                g_state_03002810->panel->unknown_01_1 = 0;
            }
        }
        if (g_state_03002810->panel->unknown_8E_4 ||
            g_state_03002810->entries[0].slot == g_state_03002810->entries[0].target) {
            g_state_03002810->panel->unknown_8E_4 = 0;
            *phase = 4;
        } else {
            data_0201F4E8 = 0;
            data_0201F4E9 = 1;
            *phase = 3;
        }
        break;
    case 3:
        if (g_state_03002810->panel->state == 3)
            break;
        if (g_state_03002810->panel->state == 4)
            *phase = 4;
        if (++data_0201F4E8 > 5)
            *phase = data_0201F4E9;
        break;
    case 4:
        break;
    }
}
