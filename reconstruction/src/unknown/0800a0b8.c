#include "ffta/types.h"

typedef struct ScriptContext {
    u8 bank;
    u8 index;
    s16 position;
    const u8 *script;
} ScriptContext;

typedef union {
    ScriptContext context;
    struct {
        u32 bank : 8;
        u32 index : 8;
        u32 : 16;
    } selection;
} ScriptStartup;

typedef char ScriptStartupSize[sizeof(ScriptStartup) == 8 ? 1 : -1];

extern u8 g_state_02000000[];
/* The retail entry returns its zero-extended result in the full r0 carrier. */
extern u32 RunScriptResult(ScriptContext *context);

u32 CoreFrontier_0000A0B8(u32 group, u32 use_state_index)
    ;

u32 CoreFrontier_0000A0B8(u32 group, u32 use_state_index)
{
    ScriptStartup startup;
    u32 variant_bits = use_state_index << 24;

    /* The original prepares the low-byte test before updating the bank. */

    startup.selection.bank = group;
    if (variant_bits)
        startup.selection.index = g_state_02000000[0x2191];
    else
        startup.selection.index = 0;

    /* The runner sets position and script before the interpreter reads them. */
    return RunScriptResult(&startup.context);
}
