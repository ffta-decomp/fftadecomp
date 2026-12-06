/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0800A10C.c
 * Original SHA-256: 04c37e12b6b3c61347f64b014c409f06c860ba49b4cc8fc49c190a25408d8aef
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x0800A10C..0x0800A154: 72 bytes, including three literal words. */
typedef struct ScriptContext {
    u8 bank;
    u8 index;
    s16 position;
    const u8 *script;
} ScriptContext;

extern const u16 g_table_08A1A908[];
extern u8 g_state_02000000[];
extern u32 func_0800A154(ScriptContext *context);

u8 func_0800A10C(ScriptContext *context)
{
    u8 result = 0;
    const u8 *bank = (const u8 *)g_table_08A1A908 +
        g_table_08A1A908[context->bank];

    context->script = bank + ((const u16 *)bank)[context->index];
    context->position = 0;
    if ((u8)func_0800A154(context) == 1)
        result = g_state_02000000[0x219C];
    return result;
}
