#ifndef ABILITY_SELECTION_ROWS_INTERFACES_H
#define ABILITY_SELECTION_ROWS_INTERFACES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct AbilityDefinition {
    u16 caption;
    u16 value;
    u8 unknown_04[2];
    u8 category;
    u8 requirement;
} AbilityDefinition;
typedef struct AbilityRow {
    u16 index;
    u16 flags;
    u32 unknown_04;
    u32 caption;
    u16 value;
    u8 available;
    u8 requirement;
    u8 category;
    u8 unknown_11[3];
} AbilityRow;
typedef struct AbilityListObject {
    u32 count;
    const u8 *field_04; /* ROM pointer role remains unresolved. */
    u32 unknown_08;
    u8 x, y, width, height;
    u16 tile;
    u8 flags;
    u8 unknown_13;
    u16 field_14;
    u8 line_height;
    u8 field_17;
    AbilityRow *items;
    u8 unknown_1c[532];
    AbilityRow rows[1]; /* Caller-owned trailing rows; capacity is not inferred. */
} AbilityListObject;
typedef struct AbilityScene {
    u8 unknown_0000[0x1131];
    u8 mode;
    u8 unknown_1132;
    u8 selected_row;
    u8 row_ids[256];
    u8 unknown_1234[0x9b0];
    u8 unit[64];
    u8 requirements[0xe8];
    u8 *availability;
} AbilityScene;
extern AbilityScene *gAbilityScene;
extern const AbilityDefinition *const gAbilityDefinitions[];
extern const u8 gListDescriptor_085567F0[];
extern const AbilityDefinition *SelectUnitAbilityList(const u8 *, u8, u8 *, u8 *);
extern u32 FindJobMatchingUnitProperty12(const u8 *);
extern u32 EnumerateEquipmentAbilities(const u8 *, u8 *, u8);
extern const AbilityDefinition *GetAbilityListEntry(u8, u8);

typedef char AbilityRowSize[(sizeof(AbilityRow)==20)?1:-1];
typedef char DefinitionSize[(sizeof(AbilityDefinition)==8)?1:-1];
typedef char RowStorageOffset[((u32)&((AbilityListObject *)0)->rows==560)?1:-1];
typedef char UnitOffset[((u32)&((AbilityScene *)0)->unit==0x1be4)?1:-1];
typedef char AvailabilityOffset[((u32)&((AbilityScene *)0)->availability==0x1d0c)?1:-1];
#endif


/* Retail forms the enabled-array base before adding the current ID. This
 * pointer lives only for this observation; the scene is read at every site. */
static inline u8 ReadAvailableAbility(AbilityScene *scene, u32 index)
{
    u8 *available = scene->availability;
    available += 64;
    return available[index];
}

/* Preserve the distinct slot paths: their caches, filters and output writes
 * differ even where the visible row format is shared. */
u32 BuildAbilitySelectionRows(AbilityListObject *list, u32 *selected_row)
{
    struct {
        u16 emitted_ids[256];
        u8 first, last;
    } range_scratch;
    u8 reaction_ids[256];
    u8 support_ids[256];
    u8 movement_ids[256];
    u32 selected = 0;
    AbilityRow *row;
    s32 index, count, available_count;
    u16 *emitted;
    register u32 choice __asm__("r10");
    register u32 raw_choice __asm__("r3");
    u32 ability;
    u32 mode_value;
    AbilityScene *initial_scene;
    register AbilityScene **scene_root __asm__("r9");
    register AbilityScene **initial_root __asm__("r1");

    *selected_row = 0;
    list->field_04 = gListDescriptor_085567F0;
    list->x = 0;
    list->y = selected;
    list->width = 20;
    list->height = 13;
    list->tile = 0x1a7;
    list->flags = 0;
    list->field_14 = selected;
    list->line_height = 16;
    list->field_17 = 0;
    list->items = list->rows;
    initial_root = &gAbilityScene;
    scene_root = initial_root;
    __asm__("" : "+r"(scene_root), "+r"(initial_root));
    initial_scene = *initial_root;
    raw_choice = initial_scene->row_ids[initial_scene->selected_row];
    choice = raw_choice;
    /* Original has a real byte working word plus its saved high copy. */
    __asm__("" : "+r"(choice), "+r"(raw_choice));

    mode_value = initial_scene->mode;
    if (mode_value == 0) {
        const AbilityDefinition *definitions;
        const AbilityDefinition *definition;
        u32 zero_row_flags;
        AbilityScene **range_call_root;
        definitions = SelectUnitAbilityList(initial_scene->unit, 1, &range_scratch.first, &range_scratch.last);
        {
            register AbilityScene **post_call_root __asm__("r2");
            /* Original consumes this fresh root immediately after the helper. */
            __asm__("mov %0, %1" : "=l"(post_call_root) : "h"(scene_root));
            {
                register const u8 *selected_byte __asm__("r0") = (const u8 *)*post_call_root;
                register u32 selected_byte_offset __asm__("r3") = (u32)&((AbilityScene *)0)->unit[7];
                /* Original low-register ADD writes flags, then reads one byte. */
                __asm__("add %0, %1" : "+l"(selected_byte)
                    : "l"(selected_byte_offset) : "cc");
                selected = *selected_byte;
            }
        }
        count = 0;
        {
            register u32 row_start __asm__("r0");
            /* Actual 140*4 byte offset: rebuild the verified row base after the call. */
            __asm__("mov %0, #140\n\tlsl %0, %0, #2\n\tadd %0, %1"
                : "=l"(row_start) : "h"(list) : "cc");
            ((AbilityRow *)row_start)->value = 0;
        }
        index = range_scratch.first;
        if (index <= range_scratch.last) {
        range_call_root = scene_root;
        /* The first range preserves this actual root address across its call;
         * availability still obtains its own original global-root reload. */
        __asm__("" : "+r"(range_call_root));
        definition = &definitions[index];
        row = list->rows;
        emitted = range_scratch.emitted_ids;
        zero_row_flags = 0;
        /* Genuine flags value survives the actual helper call in this range. */
        __asm__("" : "+r"(zero_row_flags));
        for (; index <= range_scratch.last; ++index, ++definition) {
            AbilityScene *availability_scene = gAbilityScene;
            if (ReadAvailableAbility(availability_scene, index) && definition->category) {
                *emitted = index;
                row->index = count;
                {
                    register u32 row_flags_low __asm__("r2");
                    /* Native mode0 projects the actual saved zero through R2. */
                    __asm__("mov %0, %1" : "=l"(row_flags_low) : "h"(zero_row_flags));
                    row->flags = (u16)row_flags_low;
                }
                row->caption = definition->caption;
                row->value = definition->value;
                if (definition->requirement)
                    row->available = availability_scene->requirements[index];
                else
                    row->available = 255;
                GetAbilityListEntry((*range_call_root)->unit[6], (u8)index);
                row->requirement = definition->requirement;
                row->category = definition->category;
                ++row;
                ++emitted;
                ++count;
            }
        }
        }
        list->count = count;
        return selected;
    } else if (mode_value == 1) {
        const AbilityDefinition *definitions;
        const AbilityDefinition *definition;
        u32 zero_row_flags;
        initial_scene->unit[54] = raw_choice;
        ability = FindJobMatchingUnitProperty12((*scene_root)->unit);
        (*scene_root)->unit[8] = ability;
        selected = (*scene_root)->unit[8];
        definitions = SelectUnitAbilityList((*scene_root)->unit, 2, &range_scratch.first, &range_scratch.last);
        count = 0;
        {
            register u32 row_start __asm__("r0");
            /* Original mode1 repeats this verified post-call row-base producer. */
            __asm__("mov %0, #140\n\tlsl %0, %0, #2\n\tadd %0, %1"
                : "=l"(row_start) : "h"(list) : "cc");
            ((AbilityRow *)row_start)->value = 0;
        }
        index = range_scratch.first;
        if (index <= range_scratch.last) {
        definition = &definitions[index];
        row = list->rows;
        emitted = range_scratch.emitted_ids;
        zero_row_flags = 0;
        /* Genuine flags value survives the actual helper call in this range. */
        __asm__("" : "+r"(zero_row_flags));
        for (; index <= range_scratch.last; ++index, ++definition) {
            if (choice != 1 &&
                (!ReadAvailableAbility(*scene_root, index) || !definition->category))
                continue;
            if (gAbilityScene->unit[53] == index)
                *selected_row = count;
            *emitted = index;
            row->index = count;
            row->flags = zero_row_flags;
            row->caption = definition->caption;
            row->value = definition->value;
            if (definition->requirement)
                row->available = gAbilityScene->requirements[index];
            else
                row->available = 255;
            GetAbilityListEntry(gAbilityScene->unit[6], (u8)index);
            row->requirement = definition->requirement;
            row->category = definition->category;
            ++row;
            ++emitted;
            ++count;
        }
        }
        list->count = count;
        return selected;
    } else if (mode_value == 2) {
        const AbilityDefinition *definitions;
        register const u8 *enum_unit __asm__("r0");
        register u8 *enum_out __asm__("r4");
        register const u8 *enum_base __asm__("r12");
        definitions = gAbilityDefinitions[initial_scene->unit[6]];
        initial_scene->unit[58] = raw_choice;
        selected = raw_choice;
        enum_unit = (*scene_root)->unit;
        enum_out = reaction_ids;
        __asm__("" : "+r"(enum_unit), "+r"(enum_out));
        available_count = (u8)EnumerateEquipmentAbilities(enum_unit, enum_out, 2);
        count = 0;
        index = 0;
        if (count < available_count) {
        /* Original captures the actual OUT base after the call/entry guard. */
        __asm__("mov %0, %1" : "=r"(enum_base) : "l"(enum_out));
        row = list->rows;
        do {
            const AbilityDefinition *definition;
            ability = enum_base[index];
            row->index = count;
            {
                register u32 row_zero __asm__("r3");
                /* Original enum2/3 defines this real zero inside each row. */
                __asm__ volatile("mov %0, #0" : "=l"(row_zero) : : "cc");
                row->flags = (u16)row_zero;
            }
            definition = &definitions[ability];
            row->caption = definition->caption;
            row->value = definition->value;
            row->available = ReadAvailableAbility(*scene_root, ability);
            row->requirement = definition->requirement;
            row->category = definition->category;
            (*scene_root)->row_ids[count] = ability;
            ++row;
            ++count;
            ++index;
        } while (index < available_count);
        }
        list->count = count;
        return selected;
    } else if (mode_value == 3) {
        const AbilityDefinition *definitions;
        definitions = gAbilityDefinitions[initial_scene->unit[6]];
        initial_scene->unit[59] = raw_choice;
        selected = raw_choice;
        available_count = (u8)EnumerateEquipmentAbilities((*scene_root)->unit, support_ids, 3);
        count = 0;
        index = 0;
        if (count < available_count) {
        row = list->rows;
        do {
            const AbilityDefinition *definition;
            ability = support_ids[index];
            row->index = count;
            {
                register u32 row_zero __asm__("r3");
                /* Original enum2/3 defines this real zero inside each row. */
                __asm__ volatile("mov %0, #0" : "=l"(row_zero) : : "cc");
                row->flags = (u16)row_zero;
            }
            definition = &definitions[ability];
            row->caption = definition->caption;
            row->value = definition->value;
            row->available = ReadAvailableAbility(*scene_root, ability);
            row->requirement = definition->requirement;
            row->category = definition->category;
            (*scene_root)->row_ids[count] = ability;
            ++row;
            ++count;
            ++index;
        } while (index < available_count);
        }
        list->count = count;
        return selected;
    } else {
        const AbilityDefinition *definitions;
        definitions = gAbilityDefinitions[initial_scene->unit[6]];
        initial_scene->unit[60] = choice;
        selected = choice;
        available_count = (u8)EnumerateEquipmentAbilities((*scene_root)->unit, movement_ids, 5);
        count = 0;
        index = 0;
        if (count < available_count) {
        row = list->rows;
        do {
            const AbilityDefinition *definition;
            ability = movement_ids[index];
            row->index = count;
            row->flags = 0;
            definition = &definitions[ability];
            row->caption = definition->caption;
            row->value = definition->value;
            row->available = ReadAvailableAbility(*scene_root, ability);
            row->requirement = definition->requirement;
            row->category = definition->category;
            (*scene_root)->row_ids[count] = ability;
            ++row;
            ++count;
            ++index;
        } while (index < available_count);
        }
        list->count = count;
        return selected;
    }
}
