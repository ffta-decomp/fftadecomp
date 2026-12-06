/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
enum { RESPONSE_EQUIPMENT_LAST_SLOT = 4, RESPONSE_FIRST_EQUIPMENT_FIELD = 29, RESPONSE_LAST_CODE_INDEX = 2 };
struct ItemResponseCodeView { u8 prefix[26]; u8 response_codes[3]; u8 tail[3]; };
extern const struct ItemResponseCodeView gItemResponseDefinitions[] __asm__("itemDefinitions");
extern unsigned ReadUnitField(void *unit, u8 field);
extern u16 SelectItemResponseCode(u16 group, u16 left, u16 right) __asm__("CoreRegion_0012F914");


u16 FoldEquippedItemResponseCodes(void *unit, u8 group, u8 response_code) __asm__("ApplyEquipmentAbilityValueTransforms");
u16 FoldEquippedItemResponseCodes(void *unit, u8 group, u8 response_code)
{
    int slot;
    for (slot = 0; slot <= RESPONSE_EQUIPMENT_LAST_SLOT; slot++) {
        unsigned item = ReadUnitField(unit, (u8)(slot + RESPONSE_FIRST_EQUIPMENT_FIELD));
        if (item) {
            const struct ItemResponseCodeView *definition = &gItemResponseDefinitions[item];
            int index;
            for (index = 0; index <= RESPONSE_LAST_CODE_INDEX; index++)
                response_code = SelectItemResponseCode(group, (u16)(s8)response_code, definition->response_codes[index]);
        }
    }
    return (u16)(s8)response_code;
}
