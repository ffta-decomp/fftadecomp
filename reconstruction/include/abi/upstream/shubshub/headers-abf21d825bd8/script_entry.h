#ifndef SCRIPT_ENTRY_H /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; include/script_entry.h; SHA256 e833cf079442ceff466ed7a3a1bb4986f7ea45a6b3b70e720884f8e413669542; original notices retained. */
#define SCRIPT_ENTRY_H

#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h"

typedef struct ScriptEntry {
    u8 unknown_00;
    u8 identifier;
    u16 value;
    u8 unknown_04[2];
    u8 selector;
    u8 unknown_07;
    u16 flags;
    u8 unknown_0A[2];
} ScriptEntry;

extern const ScriptEntry g_table_08563A70[];

#endif
