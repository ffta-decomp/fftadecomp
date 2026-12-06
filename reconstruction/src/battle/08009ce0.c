/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct Unit {u8 gap[40];u16 flags;};
struct Game {u8 gap[0x3c24];u32 flags;};
extern struct Unit gUnits[];
extern struct Game gGame;
extern u8 GetGameFlag(int);
extern void SetGameFlag(int,int);
extern u8 CheckOption(int);
extern u8 Check8280(struct Unit *);
extern u8 Check8364(struct Unit *);
extern u8 Check8348(struct Unit *);
extern u8 CheckD92C(struct Unit *);
extern struct Unit * FindUnit(int);
extern void TriggerEvent(int);


u8 TryTriggerRosterEvent170(void)
{
    struct Unit *unit;
    if (GetGameFlag(64)) return 0;
    if (!CheckOption(0)) return 0;
    unit = gUnits;
    if ((unit->flags & 129) && (Check8280(unit) || Check8364(unit))) {
        if (Check8280(unit) && !CheckD92C(unit) && !Check8364(unit) && !Check8348(unit)) SetGameFlag(0x256,1);
        TriggerEvent(170);
        gGame.flags |= 4;
        return 1;
    }
    unit = FindUnit(8);
    if (unit && (unit->flags & 129) && Check8280(unit) && !CheckD92C(unit) && !Check8364(unit)) SetGameFlag(0x257,1);
    return 0;
}
