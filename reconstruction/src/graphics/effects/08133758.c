/* Upstream reuse/adaptation: shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08133758.c.
 * Export name and evidence-comment removal only; source logic unchanged. */
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08133758.c; original notices retained, no additional license grant. */

typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
    u8 unknown_2A[0xD9];
    u8 field_103;
    u8 group;
} Unit133758;

typedef struct {
    u32 unknown_00;
    Unit133758 *unit;
    u8 unknown_08[0x1E];
    u16 flags;
} State133758;

typedef struct {
    u16 group : 4;
    u16 count : 7;
    u16 unknown_0B : 5;
    u8 unknown_02[2];
} __attribute__((packed)) GroupRecord;

typedef struct {
    u8 unknown_0000[0x3C3C];
    GroupRecord groups[24];
} Global133758;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern Global133758 g_state_02000000;
extern BufferInitializer const g_callbacks_0836D4B8[];
extern u8 func_080C832C(Unit133758 *unit);
extern u8 func_080C95A8(u16 index);

/* Complete original span: 154 bytes at 0x08133758. */
void EffectCallback_00133758(State133758 *state)
{
    s32 i;

    if (!(state->flags & 0x10) && func_080C832C(state->unit)) {
        state->unit->flags &= ~0x40;
        for (i = 0; i < 24; i++) {
            if (g_state_02000000.groups[i].group == state->unit->group) {
                g_callbacks_0836D4B8[0](&g_state_02000000.groups[i], sizeof(GroupRecord));
                if (state->unit->field_103 != 0 && func_080C95A8(13) != 1)
                    state->unit->field_103--;
                return;
            }
        }
    }
}
