#include "ffta/types.h"
struct ChoiceUnit { u8 unknown_000[246]; u8 x; u8 y; };
struct ChoiceOwner { struct ChoiceUnit *unit; };
struct BattleChoiceContext {
    struct ChoiceOwner *owner;
    struct ChoiceOwner *reference;
    struct ChoiceOwner **group_08;
    struct ChoiceOwner **group_0c;
    u16 count_10;
    u16 count_12;
};
extern u32 ReadRandomValue(void);
extern s32 DirectionFromCoordinateDelta(s8, s8);
