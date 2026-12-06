/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801539C.c
 * Original SHA-256: 67381b7fb039088197aa758622404150f7d7aac9caa1a4b8efa770f7397014b1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

typedef struct TextState TextState;

extern void InitializeTextContext(TextState *state, const void *source)
    __asm__("func_08013528");
extern u16 MeasureEncodedTextWidth(const u8 *text) __asm__("func_08014778");
extern void AdjustTextContextOffset(TextState *state, s16 amount)
    __asm__("func_08013728");
/* Keep this caller's original halfword result and byte argument views. */
extern u16 ProcessEncodedTextStream(TextState *state, void *buffer, const u8 *text,
                                    u8 style, u8 mode)
    __asm__("func_08015110");

static inline s16 centered_text_offset(const u8 *text, u8 width)
{
    u16 text_width = MeasureEncodedTextWidth(text);

    return (width * 8 - text_width) / 2;
}

/* Complete target: 0x0801539C..0x080153FC, 96 bytes. */
u16 RenderEncodedTextCenteredInTiles(TextState *state, void *buffer, const u8 *text,
                                     u8 style, u8 width)
    __asm__("func_0801539C");

u16 RenderEncodedTextCenteredInTiles(TextState *state, void *buffer, const u8 *text,
                                     u8 style, u8 width)
{
    s16 offset;

    InitializeTextContext(state, buffer);
    offset = centered_text_offset(text, width);
    AdjustTextContextOffset(state, offset);
    return ProcessEncodedTextStream(state, buffer, text, style, 0);
}
