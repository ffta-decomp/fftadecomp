/* Typed ability-chain interfaces; addresses are supplied by module symbol maps. */

#include "ffta/types.h"


extern u32 AiUnitField27HasBit12(const u8 *unit);
extern const u8 *AiSelectUnitAbilityList(const u8 *unit, u8 slot,
                                         u8 *first_index, u8 *last_index);
extern u32 AiIsAbilityInRoster(const u8 *unit);
extern u32 AiMapSpecialItemIndex(u8 ability_index);
extern u32 AiGetInventoryAvailableQuantity(u16 item_id);
extern u32 AiIsAbilityAvailable(const u8 *unit, u8 ability_index);
extern u32 AiCanEnumerateAbilityForMode(const u8 *unit, u16 ability_id, s8 mode);
extern u32 AiCollectAvailableAbilityIds(u16 *output, const u8 *unit,
                                        u32 mode);
extern u32 AiAbilityIdAlreadySelected(u16 ability_id, const u16 *output,
                                      s32 count);
extern void AiGetEquipmentItemsForUnit(const u8 *unit, u16 *equipment_items);
extern u32 AiGetAbilityProperty(u16 ability_id, u8 selector);
extern u32 AiReadUnitField(const u8 *unit, u8 selector);
extern u32 AiUnitField19IsZero(const u8 *unit);
extern u32 AiUnitStateEBHasBit7(const u8 *unit);
extern u32 AiUnitStateECBit0(const u8 *unit);
extern u32 AiUnitStateE8HasBit7(const u8 *unit);
extern u32 AiUnitStateE9HasBit0(const u8 *unit);
extern u32 AiUnitStateEBHasBit3(const u8 *unit);
extern u32 AiUnitStateEBHasBit4(const u8 *unit);
extern u32 AiGetItemProperty(u16 item_id, u8 selector);
extern u32 AiGetUnitCostModifier(const u8 *unit);
extern u32 AiEquipmentHasAbilityGate(const u8 *unit);
extern u32 AiFindAbilityEquipmentItems(const u8 *unit, u16 *equipment_items);
extern s32 AiGetAbilityCostForUnit(const u8 *unit, u16 ability_id);
