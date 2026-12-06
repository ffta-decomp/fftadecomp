/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed int s32;
struct SelectionContext { u8 unknown[88]; u32 current; u32 requested; u32 previous; };
struct InventoryRecord { u16 item_id; u8 count; u8 unknown; };
typedef char RecordSize[(sizeof(struct InventoryRecord)==4)?1:-1];
typedef char ContextSize[(sizeof(struct SelectionContext)==100)?1:-1];
extern struct SelectionContext *gCapacitySelectionContext;

extern const struct InventoryRecord FirstInventoryRecords[] asm("data_02001940");
extern const struct InventoryRecord SecondInventoryRecords[] asm("data_02001EE4");

#define ACTIVE_CONTEXT gCapacitySelectionContext
extern s32 RetailCall_080caa74(void);
extern u32 RetailCall_080cca80(void);



/* Capacity rejection for the selected inventory/queue category. */
u32 SelectedCategoryAtCapacity(void)
{
    s32 category = ACTIVE_CONTEXT->current >> 16;
    if ((ACTIVE_CONTEXT->previous >> 16) == category && category != 0)
        return 0;
    switch (category) {
    case 0: {
        u16 item_id = ACTIVE_CONTEXT->requested;
        const struct InventoryRecord *record = FirstInventoryRecords;
        int index;
        for (index = 0; index < 361; index++, record++) {
            if (record->item_id == item_id)
                return record->count == 99;
        }
        record = SecondInventoryRecords;
        for (index = 0; index < 14; index++, record++) {
            if (record->item_id == item_id)
                return record->count == 99;
        }
        break;
    }
    case 1:
        return RetailCall_080caa74() == 64;
    case 2:
        return (u8)RetailCall_080cca80() == 20;
    }
    return 0;
}
