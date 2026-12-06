/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef unsigned short u16;
extern u8 UnitField27HasBit15(void *unit);
extern u8 UnitQuery_000CB65C(void *unit, int mode);
extern u16 UnitQuery_000CB750(void *unit);


u16 ReadUnitRecordProperty5AndSlot(void *unit, u8 *output)
{
    if (UnitField27HasBit15(unit))
        *output = UnitQuery_000CB65C(unit, 0);
    else
        *output = UnitQuery_000CB65C(unit, 1);
    return UnitQuery_000CB750(unit);
}
