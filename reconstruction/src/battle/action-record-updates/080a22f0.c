/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080A22F0.c
 * Original SHA-256: a5e4c8ae473cabe7ca3688b2931a4348495f12a246b5964d9056ca03a5385264
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x18];
    u16 current_hp;
    u8 unknown_1A[0xD8];
    u8 counter_F2;
} Unit080A22F0;

typedef struct {
    Unit080A22F0 *unit;
    u8 unknown_04[0x7C];
    void *entries;
} UnitState080A22F0;

typedef struct {
    UnitState080A22F0 *state;
    u16 flags;
    u16 adjustment;
} Update080A22F0;

typedef struct {
    u8 unknown_0000[0x3C2B];
    u8 counter_3C2B;
} Global080A22F0;

extern Global080A22F0 g_state_02000000;
extern u8 UnitField19IsZero(const void *object) __asm__("func_080C8280");
extern s32 ReadUnitField(const void *object, u32 selector) __asm__("func_080C7EA4");
extern u8 ReadNormalizedUnitStateE8Bit2(void *unit) __asm__("func_0812F17C");
extern u8 IsUnitStateE8Bit2Set(const void *object) __asm__("func_080CD8CC");
extern u8 func_080C8240(void *data);
extern void func_08099BAC(UnitState080A22F0 *state);

/* 0x080A22F0..0x080A23B8:
 * 30 B5 04 1C 20 68 00 68 25 F0 C2 FF 00 06 00 28
 * 52 D1 20 68 00 68 13 21 25 F0 CC FD E1 88 00 04
 * 00 14 40 1A 00 04 05 0C 00 28 32 DC 00 25 20 68
 * 00 68 8C F0 2B FF 00 06 00 28 05 D0 A1 88 80 22
 * 12 01 10 1C 08 43 A0 80 A1 88 80 22 52 01 10 1C
 * 08 43 A0 80 20 68 00 68 2B F0 C0 FA 00 06 00 28
 * 14 D1 20 68 00 68 F2 30 01 78 FE 29 00 D8 01 31
 * 01 70 20 68 00 68 25 F0 6B FF 00 06 00 28 05 D0
 * 0F 49 10 48 09 18 08 78 01 30 08 70 20 68 F7 F7
 * 15 FC 20 68 00 68 14 21 25 F0 8C FD 29 04 00 04
 * 81 42 06 DD 20 68 00 68 14 21 25 F0 83 FD 00 04
 * 05 0C 20 68 00 68 05 83 30 BC 01 BC 00 47 00 00
 * 00 00 00 02 2B 3C 00 00. */
enum BattleRecordHpField {
    BATTLE_RECORD_CURRENT_HP_FIELD = 19,
    BATTLE_RECORD_MAX_HP_FIELD = 20
};

void ApplyBattleRecordHpAdjustment(Update080A22F0 *update) __asm__("func_080A22F0");
void ApplyBattleRecordHpAdjustment(Update080A22F0 *update)
{
    s16 remaining_hp;
    s32 current;

    if (UnitField19IsZero(update->state->unit))
        return;

    current = ReadUnitField(update->state->unit, BATTLE_RECORD_CURRENT_HP_FIELD);
    current = -(s32)update->adjustment + (s16)current;
    remaining_hp = current;
    if (remaining_hp <= 0) {
        remaining_hp = 0;
        if (ReadNormalizedUnitStateE8Bit2(update->state->unit))
            update->flags |= 0x800;
        update->flags |= 0x1000;
        if (!IsUnitStateE8Bit2Set(update->state->unit)) {
            u32 count = update->state->unit->counter_F2;

            if (count < 255)
                ++count;
            update->state->unit->counter_F2 = count;
            if (func_080C8240(update->state->unit))
                ++g_state_02000000.counter_3C2B;
        }
        func_08099BAC(update->state);
    }
    if (remaining_hp > (s16)ReadUnitField(update->state->unit, BATTLE_RECORD_MAX_HP_FIELD))
        remaining_hp = (s16)ReadUnitField(update->state->unit, BATTLE_RECORD_MAX_HP_FIELD);
    update->state->unit->current_hp = remaining_hp;
}
