/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080799C0/080799C0.c
 * Git blob 34eaf8873c7905ab6083f041fd7a0288d1041a92.
 * T4 imported the body unchanged; this version adapts its real value phases.
 * O2-REFILL69-010: typed cursors and documented, initialized constraints.
 * Whole retail range 080799C0..0807A094; no emitted inline instructions.
 */
#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h"

typedef struct {
    u16 id;
    u8 quantity;
    u8 equipped;
} ItemStock;

typedef struct {
    u16 name;
    u16 description;
    u8 unknown_04[4];
    u8 category;
    u8 unknown_09[0x17];
} ItemDefinition;

typedef struct {
    u8 unknown_0000[0x1940];
    ItemStock inventory[361];
    ItemStock extra[14];
    u8 unknown_1F1C[0x2FC1 - 0x1F1C];
    u8 flags;
} SaveInventory;

typedef struct {
    u8 unknown_000[0xC1F];
    u8 slot;
    u8 unknown_C20[0x1D0C - 0xC20];
    void *unit;
} EquipmentState;

typedef struct {
    u16 position;
    u16 unavailable;
    u16 id;
    u16 unknown_06;
    u32 name;
    u16 description;
    u8 equipped;
    u8 quantity;
    u8 bank;
    u8 unknown_11;
    u16 slot;
} EquipmentRow;

typedef struct EquipmentList {
    s32 count;
    const u8 *const *strings;
    u32 unknown_08;
    u8 x, y, width, height;
    u16 tile;
    u8 style, unknown_13;
    u16 first_row;
    u8 row_height, unknown_17;
    EquipmentRow *rows;
    u8 unknown_1C[0x230 - 0x1C];
    EquipmentRow entries[0];
} EquipmentList;

extern SaveInventory g_state_02000000;
extern const u8 *const g_table_08526680[];
extern const ItemDefinition g_table_0851D180[];
extern EquipmentState *data_03002818;
extern u32 func_080CB48C(void *object, u16 entry, u8 slot);

static inline u8 collect(const ItemStock *stock, s32 length, s32 low, s32 high,
                         ItemStock *items, u16 *indices)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        s32 category = g_table_0851D180[stock[i].id].category;
        if (category >= low && category < high && stock[i].quantity) {
            indices[count] = i;
            items[count] = stock[i];
            count++;
        }
    }
    return count;
}

static inline void set_item(EquipmentRow *row, const ItemStock *item,
                            const ItemDefinition *definitions)
{
    row->id = item->id;
    row->name = definitions[item->id].name;
    row->description = definitions[item->id].description;
    row->equipped = item->equipped;
    row->quantity = item->quantity;
}

s32 CoreScene34_000799C0(u16 mode, EquipmentList *list, u16 *selected)
{
    ItemStock items[256];
    u16 indices[256];
    register EquipmentRow *initial_rows asm("r12");
    /* Original output-count spill precedes the captured bank count. */
    s32 count;
    u8 inventory_count, extra_count;
    register s32 extra_phase asm("r10");
    s32 total, i;
    u16 first = 0xFFFF;

    list->strings = g_table_08526680;
    list->x = 0;
    list->y = 0;
    list->width = 21;
    list->height = 13;
    list->tile = 0x229;
    list->style = 0;
    list->first_row = 0;
    list->row_height = 16;
    list->unknown_17 = 0;
    {
        /* Original low R4 root dies after IP capture and this store;
         * the input list pointer is reloaded at that real consumer. */
        register EquipmentRow *root asm("r4") = list->entries;
        __asm__("" : "+r"(root));
        initial_rows = root;
        __asm__("" : : "r"(initial_rows));
        list->rows = root;
    }

    if (mode == 0) {
        inventory_count = collect(g_state_02000000.inventory, 361, 21, 24, items, indices);
        total = inventory_count;
        __asm__("" : "+r"(total));
        extra_count = collect(g_state_02000000.extra, 14, 21, 24,
                              items + total, indices + total);
    } else if (mode == 1) {
        inventory_count = collect(g_state_02000000.inventory, 361, 24, 27, items, indices);
        total = inventory_count;
        __asm__("" : "+r"(total));
        extra_count = collect(g_state_02000000.extra, 14, 24, 27,
                              items + total, indices + total);
    } else if (mode == 2) {
        inventory_count = collect(g_state_02000000.inventory, 361, 1, 20, items, indices);
        total = inventory_count;
        __asm__("" : "+r"(total));
        extra_count = collect(g_state_02000000.extra, 14, 1, 20,
                              items + total, indices + total);
    } else if (mode == 3) {
        inventory_count = collect(g_state_02000000.inventory, 361, 20, 21, items, indices);
        total = inventory_count;
        __asm__("" : "+r"(total));
        extra_count = collect(g_state_02000000.extra, 14, 20, 21,
                              items + total, indices + total);
    } else {
        inventory_count = collect(g_state_02000000.inventory, 361, 27, 30, items, indices);
        total = inventory_count;
        __asm__("" : "+r"(total));
        extra_count = collect(g_state_02000000.extra, 14, 27, 30,
                              items + total, indices + total);
    }
    /* The second scan count becomes the real SL bank/total operand. */
    extra_phase = extra_count;
    __asm__("" : "+r"(extra_phase));
    total += extra_phase;
    count = 0;
    /* Both native branches compare the input ordinal with the individual bank counts. */
    if (!(g_state_02000000.flags & 2)) {
        i = 0;
        if (i < total) {
            /* This real table base survives the unfiltered helper calls. */
            register const ItemDefinition *definitions asm("r8") = g_table_0851D180;
            u16 *index_cursor;
            ItemStock *item_cursor;
            EquipmentRow *rows;
            EquipmentRow *row;
            __asm__("" : "+r"(definitions));
            index_cursor = indices;
            item_cursor = items;
            rows = initial_rows;
            row = rows;
            do {
                s32 unavailable;
                if (item_cursor->equipped >= item_cursor->quantity)
                    unavailable = 1;
                else {
                    /* The actual return stays in R0 until the one-bit AND. */
                    register u32 eligibility asm("r0") =
                        func_080CB48C(data_03002818->unit, item_cursor->id,
                                     data_03002818->slot);
                    __asm__("" : "+r"(eligibility));
                    unavailable = eligibility & 1;
                }
                if (!unavailable && first == 0xFFFF)
                    first = count;
                row->unavailable = unavailable;
                row->position = i;
                row->id = item_cursor->id;
                row->name = definitions[item_cursor->id].name;
                row->description = definitions[item_cursor->id].description;
                row->equipped = item_cursor->equipped;
                row->quantity = item_cursor->quantity;
                if (i < inventory_count) {
                    row->bank = 0;
                    row->slot = *index_cursor;
                } else if (i < extra_phase) {
                    rows[count].bank = 1;
                    rows[count].slot = *index_cursor;
                } else {
                    rows[count].bank = 2;
                    rows[count].slot = *index_cursor;
                }
                row++;
                count++;
                index_cursor++;
                item_cursor++;
                i++;
            } while (i < total);
        }
    } else {
        i = 0;
        if (i < total) {
            u16 *index_cursor = indices;
            ItemStock *item_cursor = items;
            EquipmentRow *rows = initial_rows;
            EquipmentRow *row = rows;
            do {
                s32 unavailable = 0;
                if (func_080CB48C(data_03002818->unit,
                        ({ register u16 item_id asm("r12") = item_cursor->id;
                           __asm__("" : : "r"(item_id));
                           item_id; }), data_03002818->slot) & 1)
                    goto next_item;
                if (item_cursor->equipped >= item_cursor->quantity)
                    unavailable = 1;
                if (!unavailable && first == 0xFFFF)
                    first = count;
                row->unavailable = unavailable;
                row->position = count;
                set_item(row, item_cursor, g_table_0851D180);
                if (i < inventory_count) {
                    row->bank = 0;
                    row->slot = *index_cursor;
                } else if (i < extra_phase) {
                    rows[count].bank = 1;
                    rows[count].slot = *index_cursor;
                } else {
                    rows[count].bank = 2;
                    rows[count].slot = *index_cursor;
                }
                row++;
                count++;
    next_item:
                index_cursor++;
                item_cursor++;
                i++;
            } while (i < total);
        }
    }

    if (first != 0xFFFF)
        *selected = first;
    else
        *selected = 0;
    list->count = count;
    return count;
}
