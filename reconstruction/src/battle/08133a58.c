#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08133A58.c; SHA256 bd4e9f0a9a64f8f197eaf1f166d3fdb7eb87ce2070fc3f3bd37e47fa7c63702a; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete [0x08133A58, 0x08133ADC): 132 bytes, 63 instructions.
 * The 44 flag bits live in the two words at +0xE8 and +0xEC; both words are
 * saved before the calls and written back after the check. */
typedef struct {
    u8 unknown_00[0xE8];
    u32 flags[2];
} Unit;

extern u8 UseThreeForBattleCounterD8(u32 unit) __asm__("func_08131030");
extern void SetUnitStateE9Bit3(Unit *object, u8 enabled) __asm__("func_080CDE80");
extern u8 ReadEffectStateMaskChannel(u32 effect_id, s32 bit_index, u8 second) __asm__("func_081339A8");

enum { EFFECT_STATE_BIT_COUNT = 44 };

static inline u8 bit_is_set(const u8 *flags, s32 index)
{
    s32 byte_index = index >> 3;
    s32 bit_index = index & 7;
    u8 value = flags[byte_index];

    if ((value >> bit_index) & 1)
        return 1;
    return 0;
}

/* An inlined copy of func_081339F0 (src/081339F0.c). */
static inline u8 effect_accepts_current_states(const u8 *flags, u32 effect_id)
{
    s32 index;

    for (index = 0; index < EFFECT_STATE_BIT_COUNT; index++) {
        if (bit_is_set(flags, index)) {
            if (ReadEffectStateMaskChannel(effect_id, index, 0) == 0)
                return 0;
        }
    }
    return 1;
}

u8 CheckUnitEffectStateMask(Unit *unit, u32 effect_id) __asm__("func_08133A58");
u8 CheckUnitEffectStateMask(Unit *unit, u32 effect_id)
{
    u32 saved_state_words[2];
    u8 result;

    saved_state_words[0] = unit->flags[0];
    saved_state_words[1] = unit->flags[1];
    if (UseThreeForBattleCounterD8((u32)unit))
        SetUnitStateE9Bit3(unit, 1);
    result = effect_accepts_current_states((const u8 *)unit->flags, effect_id);
    unit->flags[0] = saved_state_words[0];
    unit->flags[1] = saved_state_words[1];
    return result;
}
