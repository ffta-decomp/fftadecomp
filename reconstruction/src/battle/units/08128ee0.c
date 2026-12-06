#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/08128EE0.c; original notices retained, no additional license grant. */

enum UnitTemplateSelectionConstant {
    UNIT_TEMPLATE_COUNT = 20,
    UNIT_TEMPLATE_SELECT_RANDOM = 2,
    UNIT_TEMPLATE_SELECT_HIGHEST_BYTE05 = 3
};

typedef struct __attribute__((packed)) {
    u32 first_word;
    u8 unknown_04;
    u8 byte_05;
    u8 unknown_06[10];
} UnitTemplateSelectionRecord;

typedef struct {
    u8 unknown_0000[0x2E78];
    UnitTemplateSelectionRecord templates[UNIT_TEMPLATE_COUNT];
} UnitTemplateSelectionState;

extern UnitTemplateSelectionState gUnitTemplateSelectionState __asm__("g_state_02000000");
extern UnitTemplateSelectionRecord gUnitTemplateRecords[] __asm__("data_02002E78");
extern const u32 gUnitTemplateFallbackWords[] __asm__("g_table_085567F0");
extern u32 NextRandom15(void) __asm__("func_08002804");
extern void EraseConfirmedCollectionRecord(u8 index) __asm__("func_080CC510");
extern u32 ReadTemplateMappedDefinitionWord(u8 index) __asm__("func_080CCB68");

u32 ConsumeSelectedUnitTemplateRecord(u8 mode) __asm__("func_08128EE0");
u32 ConsumeSelectedUnitTemplateRecord(u8 mode)
{
    u8 active[UNIT_TEMPLATE_COUNT];
    u8 selected = 0;
    UnitTemplateSelectionRecord *record = gUnitTemplateRecords;
    int count = 0;
    int i;

    for (i = 0; i < UNIT_TEMPLATE_COUNT; i++, record++)
        if (record->first_word)
            active[count++] = i;
    if (!count)
        return gUnitTemplateFallbackWords[744];
    switch (mode) {
    case UNIT_TEMPLATE_SELECT_RANDOM:
        selected = active[(s16)NextRandom15() % count];
        break;
    case UNIT_TEMPLATE_SELECT_HIGHEST_BYTE05: {
        u8 high = 0;
        for (i = 0; i < count; i++) {
            u8 index = active[i];
            if (gUnitTemplateSelectionState.templates[index].byte_05 >= high) {
                high = gUnitTemplateSelectionState.templates[index].byte_05;
                selected = index;
            }
        }
        break;
    }
    default: {
        u8 low = 99;
        for (i = 0; i < count; i++) {
            u8 index = active[i];
            if (gUnitTemplateSelectionState.templates[index].byte_05 <= low) {
                low = gUnitTemplateSelectionState.templates[index].byte_05;
                selected = index;
            }
        }
        break;
    }
    }
    EraseConfirmedCollectionRecord(selected);
    return ReadTemplateMappedDefinitionWord(selected);
}
