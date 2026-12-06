#include "items/property_access.h"
#include "items/interfaces/0806779c_bindings.h"
const char *RemainingCore48_0006779C(struct SelectionMenu *menu,u16 index)
{
    switch(menu->kind) {
    case 1: {
        const char *const *bank = battle_names;
        return bank[choices_one[(s16)index]];
    }
    case 2: {
        const char *const *bank = battle_names;
        return bank[choices_two[(s16)index]];
    }
    case 3: {
        const struct SelectedRecord *record = menu->parent->entries[(s16)index].record;
        const char *const *bank = quest_names;
        return bank[record->id];
    }
    case 4: {
        u16 name = ReadItemNameId(*menu->parent->entries[(s16)index].item);
        return content_names[name];
    }
    case 5: {
        register const u8 *category __asm__("r1") = menu->parent->entries[(s16)index].category;
        register u32 name_base __asm__("r2") = 498;
        register u32 name __asm__("r0");
        __asm__("" : "+r"(category), "+r"(name_base));
        name = name_base;
        __asm__("" : "+r"(name));
        name += *category;
        __asm__("" : "+r"(name));
        return content_names[name];
    }
    case 6: {
        register struct SelectionParent *parent __asm__("r1") = menu->parent;
        register u32 offset __asm__("r0") = (s16)index * 4;
        register union SelectionEntry *entry __asm__("r1");
        __asm__("" : "+r"(parent), "+r"(offset));
        entry = parent->entries;
        __asm__("" : "+r"(entry));
        entry = (union SelectionEntry *)((u8 *)entry + offset);
        __asm__("" : "+r"(entry));
        return GetCategoryName(entry->id);
    }
    case 7:
        return *menu->parent->entries[(s16)index].text;
    default:
        return battle_names[0];
    }
}
