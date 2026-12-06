/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080CA5C4.c
 * Original SHA-256: 973cb1a7e5743af22ac5ed27ea6c6f6735fb7b9618733b3f427b408ac8e1be5b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "jobs/unit_property_access.h"
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0x2A];
    u16 entries[5];
} EntryObject;

u32 func_080C92F0(void *object, u32 selector);
s32 func_080CA7A4(u16 entry, u8 selector);

s32 func_080CA5C4(void *object)
{
    s16 base_evasion = func_080C92F0(object, JOB_PROPERTY_BASE_EVASION);
    s32 equipment_evasion_sum = 0;
    s32 index;
    s32 display_evasion;

    for (index = 0; index < 5; index++) {
        if (((EntryObject *)object)->entries[index] != 0)
            equipment_evasion_sum += func_080CA7A4(((EntryObject *)object)->entries[index], 0x0F);
    }
    display_evasion = (s16)(base_evasion + equipment_evasion_sum);
    if (display_evasion < 0)
        display_evasion = 0;
    else if (display_evasion > 100)
        display_evasion = 100;
    return display_evasion;
}
