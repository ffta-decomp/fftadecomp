/* Source: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/080F6E74/080F6E74.c; blob 32048c80ed0428e4197b6c7c7a226b159b5fdad0. ASM-free reuse for P0; ordinary recovery credit0. */
#include "ffta/types.h"

// Target 0x080F6E74, complete [0x080F6E74, 0x080F7160), 748 bytes:

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *data;
    u8 unknown_08[12];
    s16 index;
    u16 value;
    u16 mode;
    u8 unknown_1a[2];
} Descriptor;

typedef struct {
    u8 unknown_00[4];
    u8 mode;
    u8 flag;
    u8 ready;
    u8 unknown_07;
    s8 index;
    u8 count;
    u8 unknown_0a;
    u8 delay;
    u16 counter;
    u8 unknown_0e[2];
    void *items[4];
    void *object;
    void *data;
    void *loader;
    void *scene;
    void *output;
    void *effect;
} Payload;

typedef struct {
    u16 x, y;
} Point;

typedef struct {
    Point points[4];
} PointTable;

extern const PointTable data_08149D3C;
extern const u8 data_0839BA10[];
extern const u8 data_088EAA30[];
extern const u8 data_0839BA50[];
extern const u8 data_0839BA58[];

extern void *func_080DD47C(void *);
extern s8 func_080DBC88(void *);
extern void func_080DBDA0(void *, u16 *, u16 *, u16 *);
extern void *func_080E03F8(void *, const void *, u8, u8, Point *, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern void func_080D45D0(const void *, u8, u8, u8, u8);
extern u8 func_080DD494(void *);
extern void *func_080DDF68(void *, void **, u16, u8, u8 *, const void *,
                         u16, u16, void *);
extern void *func_080DBB14(void *, u8, u8, u8, void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern u8 func_080D8924(void *, u8, u8, void *);
extern u8 func_080E0570(void **, u8);
extern void *func_080DD4A4(void *, u8);
extern u32 func_080F6C48(void *, Descriptor *, void *);
extern void *func_08005B6C(void *callback, int size, Descriptor *descriptor,
                           void *owner);
extern void *func_080DBA5C(void *);
extern u8 func_080DE244(void *);

u32 OriginalActionCallback_000F6E74(void *task, Descriptor *descriptor, Payload *payload)
{
    void *object;
    u8 animation;
    u16 size;
    u8 slot;

    switch (descriptor->phase) {
    case 0: {
        PointTable table = data_08149D3C;
        u16 x, y, z;
        Point position;

        payload->mode = 0;
        if (descriptor->index == 0x149)
            payload->mode = 1;
        payload->flag = descriptor->value;
        payload->data = descriptor->data;
        animation = 2;
        if (payload->flag != 0)
            animation = 0;
        object = func_080DD47C(payload->data);
        payload->index = func_080DBC88(object);
        func_080DBDA0(object, &x, &y, &z);
        position.x = x - table.points[payload->index].x;
        position.y = y - table.points[payload->index].y;
        payload->loader = func_080E03F8(payload->data, data_0839BA10,
            animation, 6, &position, task);
        break;
    }
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        payload->loader = func_080E05DC(payload->loader);
        if (payload->loader != 0)
            break;
        if (payload->mode == 1)
            func_080D45D0(data_088EAA30, 6, 1, 2, 1);
        if (payload->flag != 0) {
            payload->count = func_080DD494(payload->data);
            payload->delay = 1;
            descriptor->phase = 0x103;
            break;
        }
        size = 0x34;
        if (payload->mode == 1)
            size = 0x54;
        payload->scene = func_080DDF68(payload->data, &payload->object,
            size, 2, &payload->ready, data_0839BA50, 0, 0, task);
        descriptor->phase++;
        break;
    case 0x101:
        if (payload->ready == 0)
            break;
        if (payload->mode == 0)
            payload->output = func_080DBB14(payload->object, 2, 12, 0, task);
        else
            payload->output = func_080DBB14(payload->object, 1, 12, 0, task);
        payload->effect = func_080DFD8C(data_0839BA58, 1, 4, 0, task);
        payload->count = func_080D8924(payload->data, 0, 0x1E, task);
        if (payload->count == 0) {
            payload->counter = 0x5A;
            descriptor->phase = 0x104;
            break;
        }
        payload->counter = 0x1E;
        descriptor->phase++;
        break;
    case 0x102:
        if (payload->counter != 0) {
            if (--payload->counter != 0)
                break;
        }
        payload->delay = 1;
        descriptor->phase++;
        break;
    case 0x103: {
        Descriptor entry;

        func_080E0570(payload->items, 4);
        if (--payload->delay != 0)
            break;
        for (slot = 0; slot < 4; slot++)
            if (payload->items[slot] == 0)
                break;
        entry.index = payload->index;
        entry.value = payload->counter;
        entry.mode = payload->mode;
        entry.data = func_080DD4A4(payload->data, payload->counter);
        payload->items[slot] = func_08005B6C(func_080F6C48, 0x28, &entry, task);
        payload->delay = 40;
        payload->counter++;
        if (payload->counter == payload->count)
            descriptor->phase++;
        break;
    }
    case 0x104:
        payload->output = func_080DBA5C(payload->output);
        if (payload->output != 0)
            break;
        if (func_080DE244(payload->object) == 0)
            break;
        if (func_080E0570(payload->items, 4) == 0)
            break;
        descriptor->phase = 2;
        break;
    }
    return 0;
}
