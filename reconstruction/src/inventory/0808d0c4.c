/* Inventory scan idiom adapted from shubshub/fftadecomp
 * ce9961e68f9b1895829cf0e982d911f5959c1cd2, src/0808CBDC.c.
 * Sorting and writeback reconstructed from the complete original 0808D0C4 ASM.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u16 item;
    u8 quantity;
    u8 reserved;
} InventoryRecord;

typedef struct {
    u8 unknown00[8];
    u8 category;
    u8 unknown09[23];
} ItemDefinition;

typedef struct {
    s32 item;
    s32 captured;
} InventorySortPair;

extern InventoryRecord data_02001940[];
extern const ItemDefinition data_0851D180[];
extern void func_08087D98(InventorySortPair *, s32, s32, s32);

static inline u8 CaptureCategoryRecords(const InventoryRecord *inventory,
        s32 length, s32 lower, s32 upper, InventoryRecord *items, u16 *slots)
{
    s32 count = 0;
    s32 i;
    for (i = 0; i < length; i++) {
        s32 category = data_0851D180[inventory[i].item].category;
        if (category >= lower && category < upper && inventory[i].quantity) {
            slots[count] = i;
            items[count] = inventory[i];
            count++;
        }
    }
    return count;
}

#define CAPTURE_CATEGORY(lower, upper) \
    { \
        first_count = CaptureCategoryRecords(data_02001940, 361, lower, upper, \
                items, slots); \
        count = first_count; \
        second_count = CaptureCategoryRecords(data_02001940 + 361, 14, lower, upper, \
                items + count, slots + count); \
        count += second_count; \
    }

/* Complete 0x0808D0C4..0x0808D554, including all intermediate literal pools. */
u32 Source52_0008D0C4(u16 category, const u8 *unused)
{
    InventoryRecord items[256];
    u16 slots[256];
    InventorySortPair pairs[256];
    u8 first_count, second_count;
    s32 count, i;

    if (category == 0)
        CAPTURE_CATEGORY(21, 24)
    else if (category == 1)
        CAPTURE_CATEGORY(24, 27)
    else if (category == 2)
        CAPTURE_CATEGORY(1, 20)
    else if (category == 3)
        CAPTURE_CATEGORY(20, 21)
    else if (category == 4)
        CAPTURE_CATEGORY(27, 30)
    else
        CAPTURE_CATEGORY(30, 31)

    for (i = 0; i < count; i++) {
        pairs[i].item = items[i].item;
        if (i < first_count)
            pairs[i].captured = i;
        else
            pairs[i].captured = i | 0x8000;
    }
    func_08087D98(pairs, 0, count - 1, 0);
    i = 0;
    if (i < count) {
        InventoryRecord *primary_base = data_02001940;
        u16 *slot_cursor;
        register u32 slot_address asm("r3");
        InventoryRecord *overflow_base;
        u32 captured_mask;
        /* Original D4EE..D4F2 defines slotsSP1024 here in R3. The short
         * producer ends before ordinary cursor use; no virtual-SP input or
         * array-address memory constraint is involved in this address value. */
        __asm__("mov %0, #128\n\t"
                "lsl %0, %0, #3\n\t"
                "add %0, sp"
                : "=l"(slot_address) : : "cc");
        slot_cursor = (u16 *)slot_address;
        overflow_base = data_02001940 + 361;
        /* All three original address values exist before mask initialization. */
        __asm__("" : "+r"(primary_base), "+r"(slot_cursor));
        captured_mask = 0x7fff;
        /* Original D4FA..FC defines this real invariant after the loop pretest. */
        __asm__("" : "+r"(captured_mask));
        do {
        s32 pair_offset = i * sizeof(InventorySortPair);
        s32 *captured_base;
        s32 *captured_slot;
        u32 captured;
        InventoryRecord *destination;
        register u32 captured_address asm("r1");
        /* Original D4FE..D504 forms the scaled ordinal and actual field
         * base in this iteration, then consumes their one derived slot. */
        __asm__("" : "+r"(pair_offset));
        /* Pinned native layout: itemsSP0/1024B, slotsSP1024/512B,
         * pairsSP1536, captured fieldSP1540. This owns only actual ADD SP. */
        captured_address = sizeof(items) + sizeof(slots) + sizeof(s32);
        __asm__("add %0, sp" : "+l"(captured_address));
        captured_base = (s32 *)captured_address;
        captured_slot = (s32 *)((u8 *)captured_base + pair_offset);
        /* One original field address feeds both memory observations. */
        __asm__("ldrh %0, [%1]" : "=l"(captured)
                : "l"(captured_slot), "m"(*(const u16 *)captured_slot));
        /* The original indexes slots by the output ordinal, not the sorted
         * captured ordinal. Keep that association and the overflow-local slot. */
        if (*(s16 *)captured_slot >= 0) {
            register u32 slot_offset asm("r1");
            /* Original D510..514 reads this ordinal only after the branch. */
            __asm__("ldrh %0, [%1]" : "=l"(slot_offset)
                : "l"(slot_cursor), "m"(*slot_cursor));
            slot_offset *= sizeof(InventoryRecord);
            __asm__("" : "+r"(slot_offset));
            /* Original D514 destructively adds the real primary base to
             * the shifted ordinal in R1; its NZCV result is not consumed. */
            __asm__("add %0, %0, %1" : "+l"(slot_offset)
                    : "l"(primary_base) : "cc");
            destination = (InventoryRecord *)slot_offset;
        } else {
            register u32 slot_offset asm("r1");
            /* Original D528..52C performs the same actual ordinal read. */
            __asm__("ldrh %0, [%1]" : "=l"(slot_offset)
                : "l"(slot_cursor), "m"(*slot_cursor));
            slot_offset *= sizeof(InventoryRecord);
            __asm__("" : "+r"(slot_offset));
            destination = (InventoryRecord *)((u8 *)overflow_base + slot_offset);
            captured &= captured_mask;
        }
        *destination = items[captured];
        ++slot_cursor;
        ++i;
        } while (i < count);
    }
    return count;
}
