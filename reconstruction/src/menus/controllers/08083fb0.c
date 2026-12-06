#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/08083FB0/08083FB0.c; original notices retained, no additional license grant. */

/* Complete target [0x08083FB0, 0x080845B4): 1540 bytes, 756 instructions.
 *
 * The phase step of a record menu: one case per phase of
 * data_03002818->records[index], returning the new phase.  Like the other
 * record menus of this module it calls the module's inline helpers, whose
 * out-of-line copies sit after the module's last ordinary function
 * (0x0808537C, 0x080853A0, 0x08085450).
 */

typedef struct {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    u16 field_14;
    u8 field_16;
    u8 field_17;
    u16 field_18;
    u16 field_1A;
    u8 field_1C;
    u8 field_1D;
    u8 field_1E;
    u8 field_1F;
    u16 field_20;
    u16 field_22;
    u16 field_24;
    u16 field_26;
    u16 field_28;
    u16 field_2A;
} State08017424;

typedef struct {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
    u32 unknown_04;
    u16 flags;
    u8 mode;
    u8 unknown_0B;
} Descriptor08083FB0;

typedef struct {
    u8 unknown_00[8];
    u16 value_index;
    u8 unknown_0A[0xA];
} Entry08083FB0;

typedef struct {
    s32 count;
    u32 *values;
    u8 unknown_08[4];
    Descriptor08083FB0 descriptor;
    Entry08083FB0 *entries;
} Configuration08083FB0;

typedef struct {
    u8 unknown_00[0x10];
    u8 field_10;
    u8 unknown_11[3];
} ObjectEntry08083FB0;

typedef struct {
    u8 unknown_00[0x18];
    ObjectEntry08083FB0 *entries;
} Object08083FB0;

typedef struct {
    u8 unknown_00[8];
    u16 *buffer;
    u8 unknown_0C[9];
    u8 width;
    u8 rows;
    u8 unknown_17[7];
    u8 stride;
    u8 unknown_1F;
} List08083FB0;

typedef struct {
    u8 unknown_00[0x11];
    u8 row;
    u8 unknown_12[2];
} Cursor08083FB0;

typedef struct {
    State08017424 window;
    List08083FB0 list;
    Cursor08083FB0 cursor;
    u8 settings[0x14];
} Menu08083FB0;

typedef struct {
    u8 unknown_00[0x14];
    u32 field_14;
    u8 unknown_18[0x14];
    u32 field_2C;
    u16 field_30;
    u8 phase;
    u8 unknown_33[3];
    u8 selection;
    u8 unknown_37;
    u16 value;
    u8 field_3A;
    u8 unknown_3B[0xD];
    Configuration08083FB0 *configuration;
    Menu08083FB0 menu;
    const void *resource;
    u32 *values;
    Object08083FB0 *object;
} Record08083FB0;

typedef struct {
    u8 unknown_0000[0x42A];
    u8 field_42A;
    u8 delay;
    u8 unknown_042C[0xC];
    u16 field_438;
    u8 field_43A;
    u8 field_43B;
    u8 unknown_043C[0x95D - 0x43C];
    u8 field_95D;
    u8 unknown_095E[0xC0C - 0x95E];
    u16 field_C0C;
    u8 unknown_0C0E[0x1D04 - 0xC0E];
    u8 field_1D04;
    u8 unknown_1D05[0x2C88 - 0x1D05];
    Record08083FB0 records[0];
} Root08083FB0;

typedef struct {
    u8 unknown_00[0x28];
    u8 field_28;
    u8 unknown_29[0x23];
} Resource08083FB0;

typedef struct {
    u16 held;
    u16 pressed;
} Input08083FB0;

extern Root08083FB0 *data_03002818;
extern Resource08083FB0 data_030009E0[];
extern Input08083FB0 data_03000000;
extern u8 data_02003CB0[];
extern u8 data_03000990[];
extern u8 data_03000E80[];
extern void func_08017424(State08017424 *state, u32 value_00, u32 value_04,
                         u8 value_10, u8 value_11, u8 value_12, u8 value_13,
                         u16 value_14, u8 value_16, u16 value_18,
                         u16 value_1A, u8 value_17);
extern void func_08016C90(State08017424 *state, u8 mode);
extern void func_0814186C(const void *source, void *destination, u32 control);
/* The ROM tests this call's result as a full word: cmp r0, #0 right after the
 * bl at 0x080842AC, with no 16-bit narrowing. */
extern s32 func_0808389C(s32 index, u32 refresh);
extern u8 func_08083C08(s32 index);
extern u16 func_08017B68(List08083FB0 *list, s32 row);
extern u16 func_08017B50(List08083FB0 *list);
extern void func_08080F68(List08083FB0 *list, s8 row, u8 palette, u8 count);
extern void func_0807BCD8(u8 value);
extern void func_08017E28(void *settings);
extern void func_08017508(State08017424 *window, u8 appearance);
extern void func_08017D18(void *control, u8 flags);
extern u8 func_08017180(State08017424 *window);
extern void func_080812E8(u32 context, void *control, s32 enabled);
extern void func_08019A8C(void *data, u16 index, void *first, void *second);
extern u16 func_08011860(void);

/* As in src/08081DEC.c: the target forms the cursor's address (record + 0x98,
 * literal 0x2D20) at each of its three row reads and loads row from it at +0x11
 * (0x08084224, 0x0808427C, 0x080842C8). */
#define RECORD_CURSOR(index) (&data_03002818->records[index].menu.cursor)

/* An inlined copy of func_080853A0 (src/080853A0.c). */
static inline void inlined_080853A0(u32 index, State08017424 *state,
                                    const Configuration08083FB0 *configuration,
                                    u8 x, u8 y)
{
    Descriptor08083FB0 descriptor = configuration->descriptor;
    u16 selection = data_03002818->records[index].field_30;
    u16 enabled;

    if (x != 0xFF) {
        descriptor.x = x;
        descriptor.y = y;
    }
    enabled = 1;
    func_08017424(state, data_03002818->records[index].field_14,
                 data_03002818->records[index].field_2C,
                 descriptor.x, descriptor.y, descriptor.width, descriptor.height,
                 descriptor.flags, data_030009E0[selection].field_28, 5, enabled, 12);
    func_08016C90(state, descriptor.mode);
}

/* An inlined copy of func_0808537C (src/0808537C.c). */
static inline void inlined_0808537C(u32 context, Menu08083FB0 *object,
                                    s32 enabled)
{
    func_080812E8(context, &object->cursor, enabled);
    if (enabled)
        func_080812E8(context, object->settings, enabled);
}

/* An inlined copy of func_08085450 (src/08085450.c). */
static inline void inlined_08085450(void *unused, u32 *output,
                                    Configuration08083FB0 *list)
{
    u16 i;

    for (i = 0; i < list->count; i++)
        *output++ = list->values[list->entries[i].value_index];
}

/* fill16 and clear_window: the text of src/080817F8.c, whose ROM has the same
 * loop at 0x08081818..0x08081850 as this function at 0x080841C4..0x080841FE. */
static inline void fill16(u16 value, void *destination, u32 size)
{
    func_0814186C(&value, destination, ((size / 2) & 0x1FFFFF) | 0x01000000);
}

static inline void clear_window(List08083FB0 *window)
{
    u16 *buffer = window->buffer;
    u32 size = window->width * sizeof(u16);
    int row;

    for (row = 0; row < window->rows * 2; row++) {
        fill16(0, buffer, size);
        buffer += window->stride;
    }
}

u8 func_08083FB0(s32 index)
{
    switch (data_03002818->records[index].phase) {
    case 0: {
        u32 *values;
        Configuration08083FB0 *configuration;

        data_03002818->records[index].selection = 0;
        values = data_03002818->records[index].values;
        configuration = data_03002818->records[index].configuration;
        inlined_08085450(0, values, configuration);
        data_03002818->records[index].phase = 2;
        break;
    }
    case 2:
        data_03002818->delay = 0;
        inlined_080853A0(index, &data_03002818->records[index].menu.window,
                         data_03002818->records[index].configuration, 0xFF, 0xFF);
        data_03002818->records[index].phase = 3;
        break;
    case 4: {
        u32 *values;
        Configuration08083FB0 *configuration;
        u16 count;
        s32 row;

        data_03002818->delay = 0;
        values = data_03002818->records[index].values;
        configuration = data_03002818->records[index].configuration;
        inlined_08085450(0, values, configuration);
        clear_window(&data_03002818->records[index].menu.list);
        func_0808389C(index, 1);
        func_08017B68(&data_03002818->records[index].menu.list,
                      (s8)RECORD_CURSOR(index)->row);
        count = func_08017B50(&data_03002818->records[index].menu.list);
        for (row = 0; row < count; row++)
            func_08080F68(&data_03002818->records[index].menu.list, row, 12, 11);
        func_08080F68(&data_03002818->records[index].menu.list,
                      RECORD_CURSOR(index)->row, 11, 11);
        inlined_0808537C(data_03002818->records[index].field_30,
                         &data_03002818->records[index].menu, 1);
        data_03002818->records[index].phase = 6;
        break;
    }
    case 3:
        if (func_0808389C(index, 0))
            func_08080F68(&data_03002818->records[index].menu.list,
                          RECORD_CURSOR(index)->row, 11, 11);
        data_03002818->records[index].phase = 6;
        if (data_03002818->field_95D) {
            Object08083FB0 *object = data_03002818->records[index].object;
            u16 selected = func_08017B68(&data_03002818->records[index].menu.list, 0);

            func_0807BCD8(object->entries[selected].field_10);
        }
        break;
    case 6:
        data_03002818->records[index].phase = func_08083C08(index);
        inlined_0808537C(data_03002818->records[index].field_30,
                         &data_03002818->records[index].menu, 1);
        break;
    case 7:
        func_08017E28(data_03002818->records[index].menu.settings);
        inlined_0808537C(data_03002818->records[index].field_30,
                         &data_03002818->records[index].menu, 1);
        data_03002818->records[index].phase = 6;
        break;
    case 8:
        data_03002818->records[index].selection = 0xFF;
        func_08017508(&data_03002818->records[index].menu.window, 0x10);
        func_08017D18(&data_03002818->records[index].menu.cursor, 0);
        func_08017D18(data_03002818->records[index].menu.settings, 0);
        data_03002818->records[index].field_3A = 0;
        data_03002818->records[index].phase = 9;
        /* fall through: 0x0808443E runs on into case 9 at 0x08084440 */
    case 9:
        if (func_08017180(&data_03002818->records[index].menu.window))
            data_03002818->records[index].phase = 0xFF;
        break;
    case 10:
        data_03002818->field_438 += 0x80;
        data_03002818->field_42A = data_03002818->field_1D04;
        data_03002818->field_1D04 = 0;
        data_03002818->field_43B = data_03002818->field_43A;
        data_03002818->field_C0C = 0;
        data_03002818->field_43A = 3;
        func_08019A8C(data_02003CB0, data_03002818->records[index].value,
                      data_03000990, data_03000E80);
        data_03002818->records[index].phase = 11;
        break;
    case 11:
        if (func_08011860()) {
            data_03002818->delay = 10;
            data_03002818->field_43A = data_03002818->field_43B;
            data_03002818->field_1D04 = data_03002818->field_42A;
            data_03002818->field_438 -= 0x80;
            data_03002818->records[index].phase = 6;
        }
        data_03000000.held = 0;
        data_03000000.pressed = 0;
        break;
    case 12:
        /* The table has 13 entries (cmp r0, #0xC at 0x08083FD4); entry 12
         * (0x08084020) goes straight to the return. */
        break;
    }
    return data_03002818->records[index].phase;
}
