#include "text/record_callbacks.h"
#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08018E20.c; SHA256 73a2e8cc8a82aa1b940e5a40696f12a77fd0d2cc7acbee309bf7114d4a69f21e; upstream contributors; original notices retained; no additional license grant inferred. */

/* 08018E20..08018E94: 116 bytes, 50 instructions (pool words at
 * 0x08018E3C, 0x08018E40 and 0x08018E7C). */

enum { TEXT_MATCH_RECORD_COUNT = 24 };

typedef struct __attribute__((packed)) {
    u16 id : 10;
    u16 unknown_0a : 6;
} PackedTextMatchIdView;

typedef struct {
    const PackedTextMatchIdView *current;
    u32 unknown_04;
    u32 unknown_08;
    u16 id;
} TextMatchSelectionView;

typedef struct {
    const u8 *text;
    u8 unknown_04[0x12];
    u16 id;
    u8 unknown_18[0xF0];
} TextMatchRecordView;

typedef struct {
    TextMatchRecordView records[TEXT_MATCH_RECORD_COUNT];
    u8 unknown_18C0[0x790];
    TextMatchSelectionView selection;
} TextMatchOwnerView;

extern TextMatchOwnerView TextMatchOwner __asm__("g_state_02000080");
extern const u8 *const DefaultContentTextPointers[] __asm__("g_table_08526680");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *source) __asm__("func_08018C24");


u32 WriteFirstMatchedTextRecord(u8 *destination)
{
    const TextMatchRecordView *record = TextMatchOwner.records;
    s32 index;

    for (index = 0; index < TEXT_MATCH_RECORD_COUNT; index++, record++) {
        TextMatchSelectionView *selection = &TextMatchOwner.selection;

        if (record->id == (selection->current
                           ? selection->current->id : selection->id))
            break;
    }
    if (index == TEXT_MATCH_RECORD_COUNT)
        CopyEncodedTextToBuffer(destination, DefaultContentTextPointers[0]);
    else
        CopyEncodedTextToBuffer(destination, record->text);
    return 0;
}
