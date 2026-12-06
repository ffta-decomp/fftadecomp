#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08064108.c; SHA256 097e5c621c3a01679814cb557795d3585771f85ce5fc485b438acaee781ad7a6; original notices retained. */

extern ScriptState *data_0200F450;

/* Restore the preceding script state from the history. */
void func_08064108(void)
{
    ScriptState *state = data_0200F450;

    state->current = state->entries[--state->count];
}
