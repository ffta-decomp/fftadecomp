#include "graphics/background_record_layer.h"
/* Upstream reuse/adaptation: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c; Parked/080D4A28/080D4A28.c; Git blob 6bcd0e270cea235a398741e59f9babfb3e6b0d7d. Original notices/body retained. Local adaptations: primitive typedefs, exported identity, explicit existing helper declaration where required; typed JSON address bindings. */
typedef signed short s16;
typedef signed int s32;

// Target: complete [0x080D4A28, 0x080D4B64), 316 bytes, literal pool included.

typedef struct {
    u32 values[2];
} BackgroundConfigWordPair;

typedef struct {
    u32 values[4];
} BackgroundPriorityTableView;

extern const BackgroundConfigWordPair BackgroundScreenAddresses __asm__("data_08149A88");
extern const BackgroundConfigWordPair BackgroundCharacterAddresses __asm__("data_08149A90");
extern const BackgroundConfigWordPair BackgroundRecordField14Values __asm__("data_08149A98");
extern const u16 BackgroundFormatFlags[] __asm__("data_08149AA0");
extern const BackgroundPriorityTableView BackgroundPriorityValues __asm__("data_08149AA4");

extern void *CopyBytesForward(void *destination, const void *source, u32 bytes) __asm__("func_081443FC");
extern void InitializeBackgroundMapRecordNarrowArgsView(u32 screen_address, u16 format_index, u32 size_bits, u8 record_index, u32 record_field14) __asm__("func_0800AFAC");
extern void AssignBackgroundRecordLayerWideEnableView(u8 record_index, u32 enable, u8 background_layer) __asm__("func_0800BC90");
extern void SetBackgroundRecordFlag8WideEnableView(u8 record_index, u32 enable) __asm__("func_0800BCE0");
extern void SetBackgroundRecordFlag20WideEnableView(u8 record_index, u32 enable) __asm__("func_0800BD24");
extern void SetBackgroundControlShadow(u16 control, u8 background_layer) __asm__("func_080034B8");
extern void SetBackgroundHorizontalOffsetSignedView(s16 offset, u8 background_layer) __asm__("func_08003508");
extern void SetBackgroundVerticalOffsetSignedView(s16 offset, u8 background_layer) __asm__("func_08003558");
extern u32 EncodeBackgroundScreenBaseWideResult(u32 packed) __asm__("func_08003A74");
extern u32 EncodeBackgroundCharacterBase(u32 packed) __asm__("func_08003A80");

extern void SetBackgroundRecordPosition(u8 record_index, s16 x, s16 y) __asm__("func_0800BC08");

/* Keep distinct stack copies of the record/display screen bases. The record
 * flags selected by the two enable helpers retain their numeric meanings. */

void ConfigureBackgroundRecordAndLayer(u8 record_index, u8 background_layer, u16 format_index, u16 x, u16 y, u8 priority_index)
{
    BackgroundConfigWordPair record_screen_addresses;
    BackgroundConfigWordPair record_field14_values;
    BackgroundConfigWordPair display_screen_addresses;
    BackgroundConfigWordPair character_addresses;
    u16 format_flags[2];
    BackgroundPriorityTableView priority_values;

    record_screen_addresses = BackgroundScreenAddresses;
    display_screen_addresses = BackgroundScreenAddresses;
    character_addresses = BackgroundCharacterAddresses;
    record_field14_values = BackgroundRecordField14Values;
    CopyBytesForward(format_flags, BackgroundFormatFlags, sizeof(format_flags));
    priority_values = BackgroundPriorityValues;

    InitializeBackgroundMapRecordNarrowArgsView(record_screen_addresses.values[record_index], format_index, 0, record_index, record_field14_values.values[format_index]);
    AssignBackgroundRecordLayerWideEnableView(record_index, 1, background_layer);
    SetBackgroundRecordPosition(record_index, (s16)x, (s16)y);
    SetBackgroundRecordFlag8WideEnableView(record_index, 1);
    SetBackgroundRecordFlag20WideEnableView(record_index, 1);
    SetBackgroundControlShadow(EncodeBackgroundScreenBaseWideResult(display_screen_addresses.values[record_index]) |
                  EncodeBackgroundCharacterBase(character_addresses.values[format_index]) |
                  format_flags[format_index] | priority_values.values[priority_index], background_layer);
    SetBackgroundHorizontalOffsetSignedView(0, background_layer);
    SetBackgroundVerticalOffsetSignedView(0, background_layer);
}
