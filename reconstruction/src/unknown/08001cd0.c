#include "ffta/unsigned_types.h"
#define ADDRESS_03000028 0x03000028

/* Access the active IWRAM OAM bank. */
void ToggleOamBank128(void)
{
    *(volatile u8 *)ADDRESS_03000028 ^= 1;
}
