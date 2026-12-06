/* Method-local interface declarations from the frozen build. */
#include "items/property_access.h"
#include "ffta/unsigned_types.h"
typedef short s16;
struct ListContext { u8 prefix[10]; u8 ability_list; u8 gap[137]; u32 *rows; u8 unknown[8]; const u8 *direct[0]; };
struct SelectionRoot { u8 prefix[4]; u8 kind; u8 gap[1147]; u8 categories[0]; };
struct PackedNameRecord { u8 low,high,unknown[2]; };
struct AbilityEntry { u16 name; u8 rest[6]; };
extern struct SelectionRoot *gSelectionRoot;
extern const struct AbilityEntry *const gAbilityLists[];
extern const u8 *const gCatalogTexts[], *const gItemNames[];
extern const struct PackedNameRecord gRecordNames[];
extern u32 ReadUnitField(const void*,u8), GetItemProperty(u16,u8);
extern const u8 *ResolveEquipmentCategoryName(u16);







/* Select the encoded label for the active game record list. */
const u8 *ResolveSelectionRecordLabel(struct ListContext *context, s16 index)
{
    switch (gSelectionRoot->kind) {
    case 6:
    case 7:
    case 8:
    case 15: {
        const struct AbilityEntry *list = gAbilityLists[context->ability_list];
        const struct AbilityEntry *entry = &list[context->rows[index]];
        return gCatalogTexts[entry->name];
    }
    case 1:
    case 4:
    case 10:
        return gCatalogTexts[context->rows[index]];
    case 5: {
        int category = gSelectionRoot->categories[index];
        switch (category) {
        case 12:
        case 16:
        case 17:
            return gCatalogTexts[context->rows[index]];
        default: {
            const u8 *const *texts = gCatalogTexts;
            const struct PackedNameRecord *record = &gRecordNames[context->rows[index]];
            u32 low = record->low;
            return texts[(record->high << 8) | low];
        }
        }
    }
    case 12:
        return context->direct[0];
    case 2:
        return (const u8*)ReadUnitField((const void*)context->rows[index],0);
    case 3:
        return ResolveEquipmentCategoryName(*(u16*)&context->rows[index]);
    case 13:
    case 14:
        return gItemNames[ReadItemNameId(*(u16*)&context->rows[index])];
    default:
        return gItemNames[context->rows[index]];
    }
}
