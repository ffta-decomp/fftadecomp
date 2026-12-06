#include "ffta/unsigned_types.h"
/* Raw field width is retained; interpretation belongs to its consumers. */
struct ReadBattleRawUnitAttributeView { u8 prefix[0x54ba]; u8 value; };
typedef char ValueOffset[(u32)&((struct ReadBattleRawUnitAttributeView *)0)->value == 0x54ba ? 1 : -1];
extern struct ReadBattleRawUnitAttributeView gReadBattleRawUnitAttributeView;

u32 ReadBattleRawUnitAttribute(void)
{
    return gReadBattleRawUnitAttributeView.value;
}
