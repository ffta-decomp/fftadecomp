/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08013C20.c
 * Original SHA-256: 7117b5694028f7e57a58073fe4bee8dda4c3fd2c5a7abda722845856a2c87537
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

enum {
    TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET = 0x200,
    TEXT_SUBSTITUTION_FIXED_BANK_FIRST_CODE = 0x90,
    TEXT_SUBSTITUTION_FIXED_BANK_LAST_CODE = 0xAC,
    TEXT_SUBSTITUTION_FIRST_ID_BANK_COUNT = 200,
    TEXT_SUBSTITUTION_FIRST_ID_BANK_LAST_INDEX = 199,
    TEXT_SUBSTITUTION_RESULT_BIAS = 3,
};

/* 0x08013C20..0x08013E9C: 636 bytes. */
typedef struct __attribute__((packed)) {
    u16 id : 10;
    u16 unknown_0a : 6;
    u8 flags;
} PackedTextMissionSelectionView;

typedef struct {
    u8 unknown_00[0x22];
    u8 category;
    u8 unknown_23[5];
} TextSubstitutionCategoryRecordView;

typedef struct {
    PackedTextMissionSelectionView *current;
    u32 unknown_04;
    u32 unknown_08;
    u16 id;
} TextSubstitutionSelectionView;

extern TextSubstitutionSelectionView TextSubstitutionSelection __asm__("g_state_020020D0");
extern u8 TextSubstitutionRuntimeBytes[] __asm__("g_state_02000000");
extern const TextSubstitutionCategoryRecordView TextSubstitutionCategoryRecords[] __asm__("g_table_0854CD54");
extern u8 TextSubstitutionBuffer[] __asm__("data_020078B0");
extern const u8 FixedSubstitutionCodeBank[] __asm__("data_084EF3F4");
extern const u8 SelectedIdTextBankExtended[] __asm__("data_084AADFC");
extern const u8 SelectedIdTextBankFirst200[] __asm__("data_084A002C");
extern const u8 ContextSubstitutionTextBank[] __asm__("data_084B83A0");

extern u32 ReadMissionPropertyWideSelector(u16 id, u32 field) __asm__("func_080CE4DC");
extern u16 ReadContentIndexOrFallback(void) __asm__("func_0800A024");
extern u16 ExpandIndexedTextRecord(u8 *destination, const u8 *table,
                         u8 *workspace, u16 index, u32 optional_output_a_address, u32 optional_output_b_address) __asm__("func_08013E9C");

#define SELECTED_TEXT_MISSION_ID \
    (TextSubstitutionSelection.current \
        ? TextSubstitutionSelection.current->id : TextSubstitutionSelection.id)

u16 ExpandContextTextSubstitution(u8 code) __asm__("func_08013C20");

u16 ExpandContextTextSubstitution(u8 code)
{
    u16 result = 0;

    switch (code) {
    case TEXT_SUBSTITUTION_FIXED_BANK_FIRST_CODE ... TEXT_SUBSTITUTION_FIXED_BANK_LAST_CODE:
        result = ExpandIndexedTextRecord(TextSubstitutionBuffer, FixedSubstitutionCodeBank,
                               TextSubstitutionBuffer + TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET,
                               (u16)(code - TEXT_SUBSTITUTION_FIXED_BANK_FIRST_CODE), 0, 0);
        break;

    case 0x80:
        {
            u16 index;
            const u8 *table;

            if (TextSubstitutionSelection.current)
                index = TextSubstitutionSelection.current->id - 1;
            else
                index = TextSubstitutionSelection.id - 1;

            if (index > TEXT_SUBSTITUTION_FIRST_ID_BANK_LAST_INDEX) {
                table = SelectedIdTextBankExtended;
                index -= TEXT_SUBSTITUTION_FIRST_ID_BANK_COUNT;
            } else {
                table = SelectedIdTextBankFirst200;
            }
            result = ExpandIndexedTextRecord(TextSubstitutionBuffer, table,
                                   TextSubstitutionBuffer + TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET, index, 0, 0);
        }
        break;

    case 0x87:
        {
            u32 id;
            u8 index;

            id = SELECTED_TEXT_MISSION_ID;
            index = ReadMissionPropertyWideSelector(id, 0x11);

            if ((TextSubstitutionSelection.current->flags & 0x1C) == 0 && index != 0)
                index += 4;
            result = ExpandIndexedTextRecord(TextSubstitutionBuffer, ContextSubstitutionTextBank,
                                   TextSubstitutionBuffer + TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET, index, 0, 0);
        }
        break;

    case 0x13:
        {
            u32 id;
            u8 index;

            id = SELECTED_TEXT_MISSION_ID;
            if (ReadMissionPropertyWideSelector(id, 2) == 3) {
                index = 10;
            } else {
                id = SELECTED_TEXT_MISSION_ID;
                if (ReadMissionPropertyWideSelector(id, 0x37) != 0)
                    index = 8;
                else
                    index = 9;
            }
            result = ExpandIndexedTextRecord(TextSubstitutionBuffer, ContextSubstitutionTextBank,
                                   TextSubstitutionBuffer + TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET, index, 0, 0);
        }
        break;

    case 0x89:
        {
            u32 id;
            u8 index;

            id = SELECTED_TEXT_MISSION_ID;
            index = ReadMissionPropertyWideSelector(id, 0x12) + 11;
            result = ExpandIndexedTextRecord(TextSubstitutionBuffer, ContextSubstitutionTextBank,
                                   TextSubstitutionBuffer + TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET, index, 0, 0);
        }
        break;

    case 0x55:
        {
            u8 index = 16;
            u16 selection = ReadContentIndexOrFallback();
            u32 offset = selection * sizeof(TextSubstitutionCategoryRecordView);
            const TextSubstitutionCategoryRecordView *entry = (const TextSubstitutionCategoryRecordView *)
                ((const u8 *)TextSubstitutionCategoryRecords + offset);

            switch (entry->category) {
            case 0:
                index = 15;
                break;
            case 1:
                break;
            case 3:
                index = 18;
                break;
            case 2:
                index = 17;
                break;
            }
            result = ExpandIndexedTextRecord(TextSubstitutionBuffer, ContextSubstitutionTextBank,
                                   TextSubstitutionBuffer + TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET, index, 0, 0);
        }
        break;

    case 0x56:
        {
            u8 index = 0;

            switch (TextSubstitutionRuntimeBytes[0x3C2A]) {
            case 8:
                index = 20;
                break;
            case 0x31:
            case 0x39:
                index = 19;
                break;
            }
            if (index == 0) {
                result = TEXT_SUBSTITUTION_RESULT_BIAS;
                break;
            }
            result = ExpandIndexedTextRecord(TextSubstitutionBuffer, ContextSubstitutionTextBank,
                                   TextSubstitutionBuffer + TEXT_SUBSTITUTION_SCRATCH_BYTE_OFFSET, index, 0, 0);
        }
        break;
    }

    return result - TEXT_SUBSTITUTION_RESULT_BIAS;
}
