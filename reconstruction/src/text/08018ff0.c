/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018FF0.c
 * Original SHA-256: 3954461de231efc5bfc3d8431496808056963298ad44bdfcfec2a0d7fbe8c6d0
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

/* 0x08018FF0..0x0801904C: 92 bytes. */
struct __attribute__((packed)) PackedTextMissionIdView {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
};

struct TextMissionSelectionView {
    const struct PackedTextMissionIdView *current;
    u32 unknown_04;
    u32 unknown_08;
    u16 mission_id;
};

extern struct TextMissionSelectionView TextMissionSelection __asm__("g_state_020020D0");
extern const u8 *const ContentTextPointers[] __asm__("g_table_085567F0");
extern u32 ReadMissionPropertyByteSelector(u16 mission_id, u8 selector)
    __asm__("func_080CE4DC");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *source)
    __asm__("func_08018C24");

/* Field 46 is packed in four bits; its meaning remains unresolved. */
enum { MISSION_TEXT_PROPERTY_46 = 46, MISSION_PROPERTY46_TEXT_OFFSET = 97 };

u32 WriteMissionProperty46Text(u8 *destination) __asm__("func_08018FF0");

u32 WriteMissionProperty46Text(u8 *destination)
{
    u16 index = ReadMissionPropertyByteSelector(TextMissionSelection.current
                            ? TextMissionSelection.current->mission_id
                            : TextMissionSelection.mission_id, MISSION_TEXT_PROPERTY_46);

    if (index != 0)
        index += MISSION_PROPERTY46_TEXT_OFFSET;
    CopyEncodedTextToBuffer(destination, ContentTextPointers[index]);
    if (index == 0)
        return 13;
    return 0;
}
