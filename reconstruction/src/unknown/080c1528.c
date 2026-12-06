#include "ffta/unsigned_types.h"
/* Raw field width is retained; interpretation belongs to its consumers. */
struct ReadBattleRawEquipmentView { u8 prefix[0x54c0]; u16 value; };
typedef char ValueOffset[(u32)&((struct ReadBattleRawEquipmentView *)0)->value == 0x54c0 ? 1 : -1];
extern struct ReadBattleRawEquipmentView gReadBattleRawEquipmentView;

u32 ReadBattleRawEquipment(void)
{
    return gReadBattleRawEquipmentView.value;
}
