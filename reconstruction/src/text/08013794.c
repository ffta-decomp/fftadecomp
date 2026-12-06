/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08013794.c
 * Original SHA-256: b45ff1f20ba3bc53f34389217f1e770f6762ed208fafcce0c29bde5ea585cadb
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/unsigned_types.h"

enum { TEXT_STYLE_COLORS_PER_GROUP = 4 };

typedef struct {
    u8 unknown_0000[0x2FC2];
    u8 palette_group : 2;
    u8 unknown_2FC2 : 6;
} TextPaletteGroupStateView;

extern TextPaletteGroupStateView TextPaletteState __asm__("g_state_02000000");
extern const u16 TextStyleColors[] __asm__("data_0841A840");

/* 08013794..080137C0: 44 bytes, 16 instructions. */
u16 GetTextColorForStyle(u8 style) __asm__("func_08013794");

u16 GetTextColorForStyle(u8 style)
{
    return TextStyleColors[(u16)(TextPaletteState.palette_group * TEXT_STYLE_COLORS_PER_GROUP + style - 1)];
}
