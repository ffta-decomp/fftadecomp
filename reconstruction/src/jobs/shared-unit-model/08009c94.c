/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef unsigned short u16;
struct GlobalUnitState { u8 prefix[40]; u16 status; u8 middle[0x3ba4-42]; unsigned flags; };
extern struct GlobalUnitState globalUnitState;
extern u8 UnitField27HasBit5(void *unit);
extern u8 UnitField27HasBit8(void *unit);
extern void CoreMutationDependency_00009AFC(unsigned event);



int TrySetGlobalUnitStateFlag(void)
{
    if ((globalUnitState.status & 129) &&
        (UnitField27HasBit5(&globalUnitState) || UnitField27HasBit8(&globalUnitState))) {
        CoreMutationDependency_00009AFC(170);
        globalUnitState.flags |= 4;
        return 1;
    }
    return 0;
}
