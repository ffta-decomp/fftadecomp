/* Original-range C reconstruction with upstream type/scan reuse:
 * https://github.com/shubshub/fftadecomp commit aac1e1343862fc1cfc96148120ca2c6e1336334b
 * Parked/080799C0/080799C0.c, blob34eaf8873c7905ab6083f041fd7a0288d1041a92.
 * Shared types/collect/set_item reused; this 7A094 body is adapted to its
 * independently read original ABI/CFG/effects. No upstream match claim.
 */
#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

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
extern ItemStock data_02001940[];
enum { PRIMARY_INVENTORY_OFFSET = 0x1940 };
extern const u8 *const g_table_08526680[];
extern const ItemDefinition g_table_0851D180[];
extern EquipmentState *data_03002818;
/* Canonical src/unknown/080cb48c.c accepts full u32 item/slot;
 * it narrows them in its own forwarding body. Preserve that ABI. */
extern u32 func_080CB48C(void *object, u32 entry, u32 slot);

/* Native derives the save root from the real stock input in each scan arm. */
static inline const ItemStock *ExtraBaseForStock(const ItemStock *stock)
{
    u32 extra_word = 361u * sizeof(ItemStock);
    __asm__ volatile("add %0, %0, %1" : "+l"(extra_word) : "l"(stock) : "cc");
    return (const ItemStock *)extra_word;
}

static inline SaveInventory *SaveBaseForStock(const ItemStock *stock)
{
    u32 base_word = 0u - PRIMARY_INVENTORY_OFFSET;
    __asm__ volatile("add %0, %0, %1" : "+l"(base_word) : "l"(stock) : "cc");
    return (SaveInventory *)base_word;
}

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

static inline u8 collect_secondary(const ItemStock *stock, s32 length, s32 low, s32 high,
                         ItemStock *items, u16 *indices)
{
    /* Original secondary table R9 dies before the count return. */
    register const ItemDefinition *definitions asm("r9") = g_table_0851D180;
    s32 count = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        s32 category = definitions[stock[i].id].category;
        if (category >= low && category < high && stock[i].quantity) {
            indices[count] = i;
            items[count] = stock[i];
            count++;
        }
    }
    return count;
}

static inline void set_item(EquipmentRow *row, const ItemStock *item)
{
    row->id = item->id;
    row->name = g_table_0851D180[item->id].name;
    row->description = g_table_0851D180[item->id].description;
    row->equipped = item->equipped;
    row->quantity = item->quantity;
}

/* 0807A094..0807A6CC original complete1592B; no selected-output arg and
 * no descriptor-header initialization here. The two actual callbacks and
 * site-specific byte snapshots are retained, including original bank tests. */
s32 CoreScene34_0007A094(u16 mode, EquipmentList *list)
{
    ItemStock items[256];
    u16 indices[256];
    /* Actual native0807A0B4 captures the defined entries address in IP.
     * Bank stores use the real container, so this capture must die before BL. */
    register EquipmentRow *rows asm("r12");
    register EquipmentRow *entries_address asm("r1")=({
        /* Native A0AE..A0B2 forms the genuine 560-byte accessed prefix
         * displacement in R6, consumed immediately by the entries ADD. */
        register u32 entries_offset asm("r6")=sizeof(EquipmentList);
        asm("" : "+r"(entries_offset));
        (EquipmentRow *)((u8 *)list+entries_offset);
    });
    SaveInventory *save_base;
    const ItemStock *extra_base;
    /* Separate actual word spill homes: count SP+0x604, snapshot +0x608. */
    s32 count;
    s32 inventory_count;
    /* The normalized u8 return becomes the real SI R9 working count.
     * Its definition overwrites the dead secondary table, before two calls. */
    register s32 extra_count asm("r9");
    s32 total;

    asm("mov %0, %1" : "=r"(rows) : "l"(entries_address));
    {
        /* Native A0B6 loads the saved list into R2, then A0B8 uses that
         * short header-write pointer. It dies before the mode dispatch. */
        register EquipmentList *header_list asm("r2")=list;
        asm("" : : "r"(header_list));
        header_list->rows=entries_address;
    }
    if (mode == 0) {
        /* Original owns this base definition in each selected scan arm. */
        extra_base = ExtraBaseForStock(data_02001940);
        save_base = SaveBaseForStock(data_02001940);
        total=collect(data_02001940,361,21,24,items,indices);
        inventory_count=total;
        extra_count=collect_secondary(extra_base,14,21,24,
                            items+total,indices+total);
    } else if (mode == 1) {
        /* Original owns this base definition in each selected scan arm. */
        extra_base = ExtraBaseForStock(data_02001940);
        save_base = SaveBaseForStock(data_02001940);
        total=collect(data_02001940,361,24,27,items,indices);
        inventory_count=total;
        extra_count=collect_secondary(extra_base,14,24,27,
                            items+total,indices+total);
    } else if (mode == 2) {
        /* Original owns this base definition in each selected scan arm. */
        extra_base = ExtraBaseForStock(data_02001940);
        save_base = SaveBaseForStock(data_02001940);
        total=collect(data_02001940,361,1,20,items,indices);
        inventory_count=total;
        extra_count=collect_secondary(extra_base,14,1,20,
                            items+total,indices+total);
    } else if (mode == 3) {
        /* Original owns this base definition in each selected scan arm. */
        extra_base = ExtraBaseForStock(data_02001940);
        save_base = SaveBaseForStock(data_02001940);
        total=collect(data_02001940,361,20,21,items,indices);
        inventory_count=total;
        extra_count=collect_secondary(extra_base,14,20,21,
                            items+total,indices+total);
    } else {
        /* Original owns this base definition in each selected scan arm. */
        extra_base = ExtraBaseForStock(data_02001940);
        save_base = SaveBaseForStock(data_02001940);
        total=collect(data_02001940,361,27,30,items,indices);
        inventory_count=total;
        extra_count=collect_secondary(extra_base,14,27,30,
                            items+total,indices+total);
    }
    total+=extra_count;
    count=0;
    if (!(save_base->flags & 2)) {
        /* Original unfiltered branch tracks this sentinel even though this
         * entry has no selected-output parameter. It is not moved into the
         * filtered branch, where the original has no sentinel test. */
        s32 i;
        u16 first=0xFFFF;
        EquipmentRow *row;
        EquipmentRow *bank_row;
        /* Original rejects an empty output before initializing either cursor. */
        if (count>=total)
            goto output_done;
        row=rows;
        bank_row=row;
        /* Native retains a separate bank-write cursor at SP+0x618.
         * Capture this initialized pointer phase; no invented memory effect. */
        asm("" : "+r"(bank_row));
        for (i=0; i<total; i++) {
            s32 unavailable;
            if (items[i].equipped >= items[i].quantity)
                unavailable=1;
            else {
                u32 equipment_result=func_080CB48C(data_03002818->unit,
                                       items[i].id,data_03002818->slot);
                /* Retail A4AE..A4B0 computes this one-bit value with a
                 * distinct mask/result carrier. Two actual Thumb ops;
                 * the surrounding call, field logic and CFG remain C. */
                asm("mov %0, #1\n\tand %0, %1"
                    : "=&l"(unavailable) : "l"(equipment_result) : "cc");
            }
            if (!unavailable && first==0xFFFF)
                first=count;
            row->unavailable=unavailable;
            row->position=i;
            set_item(row,&items[i]);
            if (i<inventory_count) {
                row->bank=0;
                row->slot=indices[i];
            } else if (i<extra_count) {
                bank_row->bank=1;
                bank_row->slot=indices[i];
            } else {
                bank_row->bank=2;
                bank_row->slot=indices[i];
            }
            row++;
            bank_row++;
            count++;
        }
    } else {
        s32 i;
        EquipmentRow *row;
        EquipmentRow *bank_row;
        /* Original rejects an empty output before initializing either cursor. */
        if (count>=total)
            goto output_done;
        row=rows;
        bank_row=row;
        asm("" : "+r"(bank_row));
        for (i=0; i<total; i++) {
            /* Native initializes SL to zero before the callback and keeps
             * this real availability state until the descriptor write. */
            register s32 unavailable asm("r10")=0;
            u8 equipped,quantity;
            asm("" : "+r"(unavailable));
            if (func_080CB48C(data_03002818->unit,items[i].id,
                             data_03002818->slot)&1)
                continue;
            /* Unlike 799C0 these bytes are sampled once before the compare,
             * and both actual stores use those original sampled values. */
            equipped=items[i].equipped;
            quantity=items[i].quantity;
            if (equipped>=quantity)
                unavailable=1;
            row->unavailable=unavailable;
            row->position=count;
            row->id=items[i].id;
            row->name=g_table_0851D180[items[i].id].name;
            row->description=g_table_0851D180[items[i].id].description;
            row->equipped=equipped;
            row->quantity=quantity;
            if (i<inventory_count) {
                row->bank=0;
                row->slot=indices[i];
            } else if (i<extra_count) {
                bank_row->bank=1;
                bank_row->slot=indices[i];
            } else {
                bank_row->bank=2;
                bank_row->slot=indices[i];
            }
            row++;
            bank_row++;
            count++;
        }
    }
output_done:
    list->count=count;
    return count;
}
