/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08023130.c
 * Original SHA-256: f67753da48677d5b3b76af7b7f7565b272aff664c3ba8bcaef5ba6bc986a2f65
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete target [0x08023130, 0x0802317A): 74 bytes, 37 instructions.

enum { BATTLE_UNIT_RECORD_BUFFER_COUNT = 13 };

typedef struct {
    void *unit;
} BattleUnitRecordEntry;

extern void RefreshSceneResourcesByMask(u32 value) __asm__("func_0802292C");
extern void *GetContentConsumerContext(void) __asm__("func_08096D7C");
extern s32 CollectBattleUnitRecordAddresses(void *context, BattleUnitRecordEntry **entries) __asm__("func_08099CDC");
extern u8 UnitField27HasBit15(void *unit) __asm__("func_080C8240");
extern u8 LoadUnitRecordSlot(void *unit, u8 mode) __asm__("func_080CB65C");
extern void RefreshScenePaletteSelection(void) __asm__("func_0801AECC");

void ReloadBattleUnitRecordSlotsAndPalette(void) __asm__("func_08023130");
void ReloadBattleUnitRecordSlotsAndPalette(void)
{
    BattleUnitRecordEntry *entries[BATTLE_UNIT_RECORD_BUFFER_COUNT];
    s32 count;
    s32 i;

    RefreshSceneResourcesByMask(2);
    count = CollectBattleUnitRecordAddresses(GetContentConsumerContext(), entries);
    for (i = 0; i < count; i++) {
        void *unit = entries[i]->unit;

        LoadUnitRecordSlot(unit, UnitField27HasBit15(unit) == 0);
    }
    RefreshScenePaletteSelection();
}
