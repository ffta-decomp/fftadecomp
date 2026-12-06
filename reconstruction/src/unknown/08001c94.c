#include "ffta/unsigned_types.h"
#define ADDRESS_03002F68 0x03002f68
#define ADDRESS_03002F58 0x03002f58

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 affine;
} OamEntry;

/* Access the active IWRAM OAM bank. */
OamEntry * GetOamBank32Buffer(void)
{
    return (OamEntry *)ADDRESS_03002F68 + (u32)*(volatile u8 *)ADDRESS_03002F58 * 32;
}
