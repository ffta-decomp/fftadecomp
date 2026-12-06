/* Upstream: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080CCFB8/080CCFB8.c.
 * Complete local native verification; no independent-authorship claim or additional license grant. */
// 0x080CCFB8 - 306 bytes: 206 of code, 2 of padding, a 12-byte literal pool
// (g_table_0851BA84, g_callbacks_0836D4B8, g_table_08520080) and 86 more
// bytes of code, ending at 0x080CD0EA.
//
// Collects indices of the requested ability type that are mastered
// (unit +0x40 progress table, bit 0x80) or taught
// by one of the unit's five equipped items.  Writes them to out and
// returns how many were written.
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"
#include "items/property_access.h"

typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct {
    u8 job_id;
    u8 ability_index;
} __attribute__((packed)) ItemAbilityPair;

typedef struct {
    u8 count;
    u8 unknown_01;
    ItemAbilityPair pairs[9];
} ItemAbilitySet;

typedef struct {
    u8 unknown_00[6];
    u8 ability_type;
    u8 unknown_07;
} AbilityTypeView;

typedef struct {
    u8 unknown_00[7];
    u8 job_id;              /* +0x07 */
    u8 unknown_08[0x22];
    u16 equipment[5];           /* +0x2A */
    u8 ability_count;         /* +0x34 */
    u8 unknown_35[0x0B];
    u8 ability_progress[0];              /* +0x40 */
} Unit;

extern const AbilityTypeView *const g_table_0851BA84[];
extern BufferInitializer const g_callbacks_0836D4B8[];
extern const ItemAbilitySet g_table_08520080[];

extern s32 ReadUnitField(const void *unit, u32 selector) __asm__("func_080C7EA4");
extern s32 GetItemProperty(u16 item_id, u8 selector) __asm__("func_080CA7A4");

/* The text of func_080CD560, inlined: the ROM repeats its
   null test, 0/1 result and u8 index narrowing at 0x080CD068-0x080CD096. */
static inline u8 HasAbilityMasteredFlag(const void *object, u8 index)
{
    const u8 *record = object;

    if (record != 0) {
        const u8 *ability_progress = record + 0x40;

        if (ability_progress[index] & 0x80)
            return 1;
    }
    return 0;
}

u8 CollectMasteredOrEquippedAbilityIndicesByType(Unit *unit, u8 *list, u8 ability_type)
    __asm__("func_080CCFB8");

u8 CollectMasteredOrEquippedAbilityIndicesByType(Unit *unit, u8 *list, u8 ability_type)
{
    u8 found[0x20];
    u8 *out = list;
    const AbilityTypeView *row;
    s32 count;
    s32 i;
    s32 k;

    row = g_table_0851BA84[ReadUnitField(unit, 3)];
    row++;
    g_callbacks_0836D4B8[0](found, sizeof(found));

    count = 0;
    for (i = 0; i <= 4; i++) {
        if (unit->equipment[i] != 0) {
            const ItemAbilitySet *item_abilities =
                &g_table_08520080[ReadItemAbilitySetId(unit->equipment[i])];

            for (k = 0; k < item_abilities->count; k++) {
                if (item_abilities->pairs[k].job_id != 0
                    && item_abilities->pairs[k].job_id == unit->job_id)
                    found[count++] = item_abilities->pairs[k].ability_index;
            }
        }
    }

    for (i = 1; i < unit->ability_count; i++, row++) {
        if (row->ability_type == ability_type) {
            if (HasAbilityMasteredFlag(unit, i)) {
                *out++ = i;
            } else {
                for (k = 0; k < count; k++) {
                    if (found[k] == i)
                        *out++ = i;
                }
            }
        }
    }

    return out - list;
}
