/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018DAC.c
 * Original SHA-256: 4bc9871a0e253ff59adab5c8eba20e4c2010570378b04fbc5151774f383f2c25
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "text/content_text.h"
#include "items/property_access.h"

typedef struct TextState {
    u8 unknown_00[0x0E];
    u16 identifier;
} TextState;

extern TextState g_state_020020D0;
extern const u8 *g_table_08526680[];
/* Preserve this caller's original halfword return and word selector ABI. */
extern u16 GetItemProperty(u16 identifier, u32 mode)
    __asm__("func_080CA7A4");
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *source)
    __asm__("func_08018C24");

/* 08018DAC..08018DF0: 68 bytes, 26 instructions. */
u32 WriteItemOrExtendedContentText(u8 *destination)
{
    u16 index;

    if (g_state_020020D0.identifier <= 0x178)
        index = ReadItemNameId(g_state_020020D0.identifier);
    else
        index = g_state_020020D0.identifier + 0x7B;
    CopyEncodedTextToBuffer(destination, g_table_08526680[index]);
    return 0;
}
