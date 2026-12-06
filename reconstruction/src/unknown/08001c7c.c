#include "ffta/unsigned_types.h"
#define ADDRESS_03002C58 0x03002c58
#define ADDRESS_03000028 0x03000028

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 affine;
} OamEntry;

/* Access the active IWRAM OAM bank. */
OamEntry * GetOamBank48Buffer(void)
{
    return (OamEntry *)ADDRESS_03002C58 + (u32)*(volatile u8 *)ADDRESS_03000028 * 48;
}
