#include "items/interfaces/08066718_bindings.h"
static inline u32 IncrementSelectionValue(u32 value)
{
    register u32 incremented __asm__("r0") = value + 1;
    __asm__("" : "+r"(incremented));
    return (u16)incremented;
}
u32 ReadSelectionValuePlusOne(struct SelectionValueMenu *,u16) __asm__("RemainingCore48_00066718");
u32 ReadSelectionValuePlusOne(struct SelectionValueMenu *menu,u16 index)
{
    register u32 result __asm__("r2") = 0;
    __asm__("" : "+r"(result));
    switch (menu->kind) {
    case 1:
        result = IncrementSelectionValue(choice_values[first_mapping[(s16)index]]);
        break;
    case 2:
        result = IncrementSelectionValue(choice_values[second_mapping[(s16)index]]);
        break;
    case 4:
        result = IncrementSelectionValue(ReadItemProperty(*menu->parent->entries[(s16)index].item,1));
        break;
    case 5:
        result = IncrementSelectionValue(ReadJobProperty(*menu->parent->entries[(s16)index].job));
        break;
    case 6:
        result = IncrementSelectionValue(alternate_values[menu->parent->entries[(s16)index].id]);
        break;
    }
    __asm__("" : "+r"(result));
    return result;
}
