#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080C9644.c; original notices retained, no additional license grant. */

typedef struct {
    u32 value;
    u8 kind;
    u8 unknown_05;
    u8 unknown_06;
    u8 unknown_07;
    u8 unknown_08;
    u8 level;
    u8 unknown_0A;
    u8 unknown_0B;
    u8 unknown_0C;
    u8 unknown_0D;
    u8 unknown_0E;
    u8 unknown_0F;
    u8 unknown_10;
    u8 unknown_11;
    u8 unknown_12;
    u8 unknown_13;
    u8 unknown_14;
    u8 unknown_15[3];
    u16 hp;
    u16 max_hp;
    u16 mp;
    u16 max_mp;
    u16 unknown_20;
    u16 unknown_22;
    u16 unknown_24;
    u16 unknown_26;
    u16 flags;
    u8 unknown_2A[0xA8];
    u16 unknown_D2;
    u8 unknown_D4[2];
    u16 unknown_D6;
    u8 unknown_D8[0x1E];
    u8 unknown_F6;
    u8 unknown_F7;
    u8 unknown_F8;
    u8 unknown_F9[7];
    u8 unknown_100;
    u8 unknown_101[4];
    u8 unknown_105;
    u8 unknown_106;
    u8 unknown_107;
} Unit;

typedef struct {
    u8 kind;
    u8 unknown_01;
    u8 unknown_02;
    u8 level;
    u8 level_spread;
    u8 unknown_05;
    u8 unknown_06;
    u8 unknown_07;
    u16 items[5];
    u16 unknown_12;
    u8 unknown_14[0x16];
    u16 flags;
    u8 unknown_2C;
    u8 unknown_2D;
} UnitSource;

typedef struct {
    u8 unknown_00;
    u8 unknown_01;
    u8 unknown_02;
    u8 unknown_03;
    u8 unknown_04[10];
} __attribute__((packed)) KindEntry;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern BufferInitializer g_callbacks_0836D4B8[];
extern const KindEntry g_table_085273D8[];
extern const u32 g_table_085516D0[];

extern s32 func_080CA7A4(u16 entry, u8 selector);
extern u32 func_080C92F0(void *object, u32 selector);
extern u8 func_080C8298(void *object);
extern u8 func_080C8240(void *object);
extern u8 func_080C8260(void *object);
extern u8 func_080C9B8C(Unit *unit);
extern s16 func_08002838(s32 range);
extern u32 func_08002804(void);
extern u8 func_080CA078(void);
extern void func_080CA268(Unit *unit, UnitSource *source);
extern void func_080C9F88(Unit *unit, UnitSource *source);
extern void func_080CA22C(Unit *unit);
extern void func_080CA2E8(Unit *unit);
extern void func_080CA0BC(Unit *unit, u8 index);
extern void func_080C9E00(Unit *unit);
extern u8 func_08009FBC(void);
extern s32 func_080C7EA4(const void *object, u32 selector);
extern void func_080C9574(u16 index, u16 enabled);

/* A stat with a random spread: the ROM repeats this block for each of the
 * seven stats at 0x080C9866-0x080C9A12, three func_080C92F0 calls apiece. */
#define VARIED(selector) \
    (func_080C92F0(unit, selector) + \
     (func_080C92F0(unit, selector) / 20 - \
      func_08002838(func_080C92F0(unit, selector) / 20 * 2)))

/* Complete [0x080C9644, 0x080C9B8C): 1352 bytes, 573 instructions.
 */
void func_080C9644(Unit *unit, UnitSource *source, u8 level)
{
    u32 i;
    s32 count;
    s32 n;
    u16 value;
    const KindEntry *entry;

    g_callbacks_0836D4B8[0](unit, sizeof(Unit));
    unit->flags |= source->flags;
    if (source->kind >= 0x14 && source->kind <= 0x17)
        unit->flags |= 0x1000;
    unit->unknown_105 = source->unknown_12;

    for (i = 0; i < 5; i++) {
        if ((func_080CA7A4(source->items[i], 6) == 1
             || func_080CA7A4(source->items[i], 6) == 2)
            && func_080CA7A4(source->items[i], 3) != 0x14) {
            /* The u8 store (ldrh/strb at 0x080C9728..0x080C972E) is lossless:
             * every id this test admits is <= 0xFC, because the only category
             * 1/2 ids above 0xFC in g_table_0851D180 (0xFD..0x108) have type
             * 0x14. */
            unit->unknown_107 = source->items[i];
            break;
        }
    }

    if (source->kind != 1) {
        entry = &g_table_085273D8[source->kind];
        unit->unknown_05 = entry->unknown_01;
        if (source->unknown_01 == 0) {
            unit->unknown_07 = entry->unknown_02;
            unit->unknown_08 = entry->unknown_03;
        } else {
            unit->unknown_07 = source->unknown_01;
            unit->unknown_08 = source->unknown_02;
        }
    } else {
        unit->unknown_05 = source->unknown_01;
        unit->unknown_07 = source->unknown_01;
        unit->unknown_08 = source->unknown_02;
    }
    if (source->unknown_2D)
        unit->unknown_100 = source->unknown_2D;
    unit->kind = source->kind;

    unit->unknown_06 = func_080C92F0(unit, 1);
    unit->unknown_0B = func_080C92F0(unit, 13);
    unit->unknown_0C = 1;
    unit->unknown_0D = func_080C92F0(unit, 14);
    unit->unknown_0E = func_080C92F0(unit, 15);
    unit->unknown_0F = func_080C92F0(unit, 16);
    unit->unknown_10 = func_080C92F0(unit, 17);
    unit->unknown_11 = func_080C92F0(unit, 18);
    unit->unknown_12 = func_080C92F0(unit, 19);
    unit->unknown_13 = func_080C92F0(unit, 20);
    unit->unknown_14 = func_080C92F0(unit, 21);

    if (func_080C8298(unit)) {
        value = func_080C92F0(unit, 23);
        if (value == 0)
            value = 10;
        unit->hp = unit->max_hp = value;
        value = func_080C92F0(unit, 24);
        if (value == 0)
            value = 10;
        unit->mp = unit->max_mp = value;
        unit->unknown_20 = func_080C92F0(unit, 26);
        unit->unknown_22 = func_080C92F0(unit, 27);
        unit->unknown_24 = func_080C92F0(unit, 28);
        unit->unknown_26 = func_080C92F0(unit, 29);
        unit->unknown_D2 = func_080C92F0(unit, 25);
        count = 10;
        if (level)
            count = level;
        unit->level = 1;
        for (n = 1; n < count; n++) {
            if (!func_080C9B8C(unit))
                break;
        }
    } else {
        value = VARIED(23);
        if (value == 0)
            value = 10;
        unit->hp = unit->max_hp = value;
        value = VARIED(24);
        if (value == 0)
            value = 10;
        unit->mp = unit->max_mp = value;
        unit->unknown_20 = VARIED(26);
        unit->unknown_22 = VARIED(27);
        unit->unknown_24 = VARIED(28);
        unit->unknown_26 = VARIED(29);
        unit->unknown_D2 = VARIED(25);
        if (level) {
            count = level;
        } else {
            if (source->level) {
                count = source->level;
            } else {
                count = func_080CA078() - 1
                        + (s16)((s16)func_08002804() % 3);
                if (count <= 0)
                    count = 1;
            }
            if (source->level_spread) {
                s32 spread = count
                             + (s16)func_08002804() % (source->level_spread + 1);

                if (spread > 0)
                    count = (u8)spread;
                else
                    count = 1;
            }
        }
        unit->level = 1;
        for (n = 1; n < count; n++) {
            if (!func_080C9B8C(unit))
                break;
        }
    }

    unit->hp = unit->max_hp;
    unit->mp = unit->max_mp;
    func_080CA268(unit, source);
    func_080C9F88(unit, source);
    func_080CA22C(unit);
    func_080CA2E8(unit);
    unit->unknown_F6 = source->unknown_05;
    unit->unknown_F7 = source->unknown_06;
    unit->unknown_F8 = source->unknown_07;
    unit->unknown_D6 = 0;
    entry = &g_table_085273D8[source->kind];
    if (entry->unknown_00)
        func_080CA0BC(unit, entry->unknown_00);
    else
        func_080C9E00(unit);
    if (source->unknown_2C) {
        unit->value = g_table_085516D0[source->unknown_2C];
        unit->unknown_106 = 1;
    }
    if (!func_08009FBC() && !func_080C8240(unit) && !func_080C8260(unit)
        && !func_080C8298(unit)) {
        /* Narrowed to u8 before the range test: lsls #24 at 0x080C9B54,
         * then the u8 subtraction at 0x080C9B56-0x080C9B5C. */
        u8 job = func_080C7EA4(unit, 3);

        if ((job >= 1 && job <= 5)
            && (unit->unknown_07 >= 2 && unit->unknown_07 <= 43))
            func_080C9574(unit->unknown_07 + 3, 1);
    }
}
