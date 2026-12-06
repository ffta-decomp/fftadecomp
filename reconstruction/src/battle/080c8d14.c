/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080C8D14.c
 * Original SHA-256: ca6dc7a4906908abcae3690195febb49acc6dc7f5c604b54fd970b3161df747f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// BuildItemGrantedAbilityGroups: [0x080C8D14, 0x080C8EBC), 424 bytes.
// Collects the abilities an item grants into a 0x1C-byte list,
// grouping consecutive entries for multi-part ability kinds.
#include "abi/upstream/shubshub/ffta.h"
#include "items/property_access.h"

typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct {
    u16 id;
} GrantedAbilityIdView;

typedef struct {
    u8 unknown_00[4];
    u8 ability_list_index;
    u8 unknown_05[0x2F];
} GrantedAbilityJobView;

typedef u8 ItemAbilitySourcePair[2];

typedef struct {
    u8 count;
    u8 unknown_01;
    ItemAbilitySourcePair entries[9];
} ItemAbilitySourceSet;

typedef struct {
    u16 id;
    u16 source_job_count;
    u8 source_jobs[4];
} GrantedAbilityGroup;

typedef struct {
    u16 count;
    u16 unknown_02;
    GrantedAbilityGroup entries[3];
} ItemGrantedAbilityGroups;

extern BufferInitializer const gGrantedAbilityGroupClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern const ItemAbilitySourceSet gItemAbilitySourceSets[] __asm__("g_table_08520080");
extern const GrantedAbilityJobView gGrantedAbilityJobDefinitions[] __asm__("g_table_08521A14");
extern s32 GetItemProperty(u16 entry, u8 selector) __asm__("func_080CA7A4");
extern const GrantedAbilityIdView *GetAbilityListEntry(u8 ability_list_index, u8 ability) __asm__("func_080CD480");

u8 BuildItemGrantedAbilityGroups(u16 item, ItemGrantedAbilityGroups *out) __asm__("func_080C8D14");
u8 BuildItemGrantedAbilityGroups(u16 item, ItemGrantedAbilityGroups *out)
{
    const ItemAbilitySourceSet *table;
    const GrantedAbilityJobView *record;
    const GrantedAbilityIdView *info;
    s32 i;
    s32 n;
    s32 k;

    gGrantedAbilityGroupClearCallbacks[0](out, 0x1C);
    table = &gItemAbilitySourceSets[GetItemProperty(item, ITEM_PROPERTY_ABILITY_SET_ID)];
    if (table->count == 0)
        return 0;
    if (table->count == 1) {
        record = &gGrantedAbilityJobDefinitions[table->entries[0][0]];
        info = GetAbilityListEntry(record->ability_list_index, table->entries[0][1]);
        out->count = 1;
        out->entries[0].id = info->id;
        out->entries[0].source_job_count = 1;
        out->entries[0].source_jobs[0] = table->entries[0][0];
        return 1;
    }
    n = 0;
    for (i = 0; i < table->count; n++) {
        record = &gGrantedAbilityJobDefinitions[table->entries[i][0]];
        info = GetAbilityListEntry(record->ability_list_index, table->entries[i][1]);
        out->count++;
        out->entries[n].id = info->id;
        switch (table->entries[i][0]) {
        case 5:
        case 9:
        case 11:
        case 22:
            out->entries[n].source_job_count = 2;
            for (k = 0; k < 2; k++)
                out->entries[n].source_jobs[k] = table->entries[i++][0];
            break;
        case 7:
        case 8:
            out->entries[n].source_job_count = 3;
            for (k = 0; k < 3; k++)
                out->entries[n].source_jobs[k] = table->entries[i++][0];
            break;
        default:
            out->entries[n].source_job_count = 1;
            out->entries[n].source_jobs[0] = table->entries[i][0];
            i++;
            break;
        }
    }
    return out->count;
}
