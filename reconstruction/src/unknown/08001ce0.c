#include "ffta/unsigned_types.h"
#define ADDRESS_03002F58 0x03002f58

/* Access the active IWRAM OAM bank. */
void ToggleSharedOamBank(void)
{
    *(volatile u8 *)ADDRESS_03002F58 ^= 1;
}
