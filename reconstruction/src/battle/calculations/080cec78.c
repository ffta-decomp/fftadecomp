/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080CEC78.c
 * Git blob efcffc2c568ae48695c1b4cc563b835feeb6e297.
 * Original body unchanged; same O2-REFILL65-009 export-name-only adaptation.
 */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080CEC78.c; original notices retained, no additional license grant. */

/* Complete [0x080CEC78, 0x080CECF2): 122 bytes, 53 instructions, including
 * the two-word literal pool at 0x080CECCC.
 */

typedef struct {
    u8 unknown_00;
    u8 flags;
    u8 unknown_02[10];
} FlagRecord080CEC78;

/* 96-byte rows, packed: every multi-byte member is read a byte at a time -
 * percent here (0x080CECD4-0x080CECE0), mask in src/080CC958.c (packed,
 * 0x080CC974-0x080CC986) and the 1-based entries in src/080CC9A0.c and
 * src/080CC9F0.c (0x080CC9CC-0x080CC9D2, 0x080CCA12-0x080CCA18). */
typedef struct {
    u32 mask;
    u16 entries[30];
    u16 percent;
    u8 entry_percents[0x1E];
} __attribute__((packed)) Row080CEC78;

extern const Row080CEC78 g_table_08528984[];
extern FlagRecord080CEC78 g_state_02002CB4[];

extern u32 func_080CE4DC(u16 index, u8 selector);
extern u32 func_08142AB0(u32 value, u32 divisor);

u32 CoreConsumer_000CEC78(u16 index, u8 slot, u8 entry)
{
    u32 value = func_080CE4DC(index, 0x36);
    const Row080CEC78 *row;
    FlagRecord080CEC78 *state;

    if (value == 0)
        return 0;
    row = &g_table_08528984[slot];
    state = &g_state_02002CB4[slot];
    if ((state->flags & 1) && (state->flags & 2))
        return value - func_08142AB0(row->entry_percents[entry - 1] * value, 100);
    return value + func_08142AB0(row->percent * value, 100);
}
