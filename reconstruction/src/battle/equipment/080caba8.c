typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
struct EquipmentValidationUnitView { u8 unknown00[6]; u8 field_06; };
extern void (*const ClearEquipmentCounters)(void *,int);
extern void (*const CopyEquipmentItems)(void *,const void *,int);
extern const u32 gEquipmentClassMasks[];
extern u32 ReadAbilitySlotBValue(const struct EquipmentValidationUnitView *);
extern u32 GetUnitProperty(const struct EquipmentValidationUnitView *,u8);
extern u32 GetItemProperty(u16,u8);
extern u32 ReadUnitField(const struct EquipmentValidationUnitView *,u8);

/* Rejection bit 7 identifies the selected slot; bit 0 is the rejection.
 * selected_slot_byte is compared through its original signed-byte view. */
enum EquipmentCombinationResult {
    EQUIPMENT_COMBINATION_ACCEPTED = 0,
    EQUIPMENT_COMBINATION_REJECTED = 1,
    EQUIPMENT_SELECTED_SLOT_REJECTED = 129
};
enum EquipmentCombinationOption {
    EQUIPMENT_IGNORE_SLOT_B_VALUE = 4
};
enum EquipmentValidationItemProperty {
    EQUIPMENT_ITEM_CATEGORY = 3,
    EQUIPMENT_ITEM_TYPE = 6
};

static inline u8 IsEquipmentCategoryAllowed(const struct EquipmentValidationUnitView *unit,u16 item,u32 slot_b_value)
{
    register u32 predicate_slot_b_value asm("r8")=slot_b_value;
    u32 class_mask=gEquipmentClassMasks[GetUnitProperty(unit,36)];
    u8 category=GetItemProperty(item,EQUIPMENT_ITEM_CATEGORY);
    if (category==22) return unit->field_06==4;
    if (class_mask&(1u<<(category-1))) goto check_special_category;
    asm("" : : "r"(predicate_slot_b_value));
    if (category==20 && predicate_slot_b_value==15) goto check_special_category;
category_rejected:
    return 0;
check_special_category:
    if (category==25 || category==23) {
        if (item==311 || item==316 || item==287) {
            if (unit->field_06!=4) goto category_rejected;
        }
    }
    return 1;
}
u32 ValidateEquipmentCombination(const struct EquipmentValidationUnitView *unit,const u16 *equipment,u8 selected_slot_byte,u8 flags) __asm__("CoreConsumer_000CABA8");
u32 ValidateEquipmentCombination(const struct EquipmentValidationUnitView *unit,const u16 *equipment,u8 selected_slot_byte,u8 flags)
{
    u16 equipped_items[5];
    u8 type_counts[8];
    register u32 slot_b_value asm("r8");
#define CAPTURED_SLOT_B_VALUE() ({ asm("" : : "r"(slot_b_value)); slot_b_value; })
    int slot;
    ClearEquipmentCounters(type_counts,8);
    CopyEquipmentItems(equipped_items,equipment,10);
    slot_b_value=(u8)ReadAbilitySlotBValue(unit);
    if (flags&EQUIPMENT_IGNORE_SLOT_B_VALUE) slot_b_value=0;
    for (slot=0;slot<5;slot++) {
        u16 item=equipped_items[slot];
        u8 equipment_type;
        u32 second_count;
        u8 *other_counter;
        u32 other_count;
        if (!item) continue;
        if (!IsEquipmentCategoryAllowed(unit,item,CAPTURED_SLOT_B_VALUE())) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
        equipment_type=GetItemProperty(item,EQUIPMENT_ITEM_TYPE);
        switch(equipment_type) {
        case 1: {
            register u32 old_count asm("r4")=type_counts[1];
            register u32 first_low7_mask asm("r0")=127;
            u32 ordinary_weapon;
            asm("" : "+r"(old_count));
            asm("" : "+r"(first_low7_mask));
            if ((old_count&first_low7_mask)>1 || type_counts[2]) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
            asm("" : : "r"(old_count));
            if (CAPTURED_SLOT_B_VALUE()==7 && ((GetItemProperty(item,7)>>1)&1)) {
reload_second:
                second_count=type_counts[2];
                goto increment_second;
            }
            ordinary_weapon=(u16)(item-1)<=251;
            if (ordinary_weapon) {
                if (type_counts[1]&128) {
                    old_count &= 127;
                    if (old_count>1) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                } else {
                    old_count &= 127;
                    if (old_count!=0 && CAPTURED_SLOT_B_VALUE()!=8) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                }
            } else {
                u8 unit_property04=ReadUnitField(unit,4);
                if (type_counts[1]&128) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                if (!((u8)(unit_property04-2)<=1 || unit_property04==13 || unit_property04==27 ||
                    unit_property04==28 || unit_property04==37 || unit_property04==112 ||
                    unit_property04==113 || unit_property04==114 || unit_property04==115 ||
                    unit_property04==83 || CAPTURED_SLOT_B_VALUE()==15)) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                type_counts[1]|=128;
            }
            type_counts[1]++;
            break;
        }
        case 2:
            second_count=type_counts[2];
            if (second_count) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
            if (type_counts[1]) {
                u8 unit_property04;
                if (!(type_counts[1]&128)) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                unit_property04=ReadUnitField(unit,4);
                if ((type_counts[1]&127)>1) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                if (!((u8)(unit_property04-2)<=1 || unit_property04==13)) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                if (CAPTURED_SLOT_B_VALUE()!=6) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
                goto reload_second;
            }
            if (CAPTURED_SLOT_B_VALUE()==6) type_counts[1]++;
            else {
increment_second:
                type_counts[2]=second_count+1;
            }
            break;
        case 7: type_counts[7]++; break;
        case 3: case 4: case 5: case 6:
            other_counter=type_counts+equipment_type;
            other_count=*other_counter;
            if (other_count) return slot==(s8)selected_slot_byte?EQUIPMENT_SELECTED_SLOT_REJECTED:EQUIPMENT_COMBINATION_REJECTED;
            goto increment_other;
        default: break;
        }
        continue;
increment_other:
        asm("" : "+r"(other_count));
        *other_counter=other_count+1;
    }
    return EQUIPMENT_COMBINATION_ACCEPTED;
}
