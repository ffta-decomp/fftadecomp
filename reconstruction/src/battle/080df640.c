/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DF640.c
 * Original SHA-256: f1dcafcae3a6b8756c1b530ab0c2ac6ee8ec99b8d920634647038806b63b3f3a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Target 0x080DF640, 282 bytes, including a 23-entry and a 5-entry jump table:
// 70b50906 0e0efdf7 17ff051c 0321e8f7 29fc041c 2404240c 281c0421 e8f722fc
// 0004030c 8d225200 601e1628 68d88000 01494018 00688746 (jump tables, cases)
// 002e04d0 301c111c 61f012ff 02e0101c 61f0e6fe 70bc01bc 0047
#include "abi/upstream/shubshub/ffta.h"

extern void *GetNestedRecordUnit(const void *) __asm__("func_080DD478");
extern s32 ReadUnitField(const void *, u32) __asm__("func_080C7EA4");
extern void StartPlayerSongDefinition(s32, u16) __asm__("func_08141570");
extern void DispatchEnabledDefinition(u16) __asm__("func_08141520");

void DispatchUnitProfileAudioDefinition(void *actor, u8 player_selector) __asm__("func_080DF640");
void DispatchUnitProfileAudioDefinition(void *actor, u8 player_selector)
{
    void *unit = GetNestedRecordUnit(actor);
    u16 unit_field3 = ReadUnitField(unit, 3);
    u16 unit_field4 = ReadUnitField(unit, 4);
    u16 definition_id = 0x11A;

    switch (unit_field3) {
    case 1:
        definition_id = 0x75;
        switch (unit_field4) {
        case 0x6D: case 0x6E: case 0x6F:
            definition_id = 0x26C;
            break;
        }
        break;
    case 2:
        definition_id = 0x76;
        break;
    case 5:
        definition_id = 0x78;
        break;
    case 6: case 8: case 9: case 15: case 17:
        definition_id = 0x92;
        break;
    case 3: case 20:
        definition_id = 0x77;
        break;
    case 7: case 11: case 12: case 13: case 14: case 16:
        definition_id = 0x7A;
        break;
    case 10: case 18:
        definition_id = 0x93;
        break;
    case 21:
        switch (unit_field4) {
        case 0x62: case 0x65:
            definition_id = 0x7A;
            break;
        case 0x61:
            definition_id = 0x93;
            break;
        case 0x63:
            definition_id = 0x26C;
            break;
        case 0x64:
            definition_id = 0x11A;
            break;
        }
        break;
    case 4: case 22:
        definition_id = 0x79;
        break;
    case 23:
        switch (unit_field4) {
        case 0x70: case 0x71: case 0x72: case 0x73:
            definition_id = 0x75;
            break;
        }
        break;
    case 19:
        definition_id = 0x75;
        break;
    }
    if (player_selector)
        StartPlayerSongDefinition(player_selector, definition_id);
    else
        DispatchEnabledDefinition(definition_id);
}
