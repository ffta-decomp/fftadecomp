#include "ffta/unsigned_types.h"
extern u8 data_03005F28;

void BattleStateDependency_0008F7F8(void)
{
    *(unsigned char *)(&data_03005F28) = 1;
}
