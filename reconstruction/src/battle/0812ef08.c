#include "battle/interfaces/0812ef08_bindings.h"

static inline u16 ReadIdentityPair(u8 index,u16 *field2,u16 *field3)
{
    u16 second;
    *field2=identity_pairs[index].field2;
    second=identity_pairs[index].field3;
    *field3=second;
    return second;
}

u32 BattleStateDependency_0012EF08(struct UnitIdentity *unit,u16 *output,u8 *selector,u8 identity_index)
{
    register u32 saved_field1 asm("r9");
    u16 identity[2];
    u16 identity_second;
    register u32 saved_field3 asm("r8");
    register u32 saved_field2 asm("r6");
    {
        register u32 raw asm("r0") = ReadUnitField(unit,1);
        saved_field1 = raw;
        asm("" : "+r"(raw) : "r"(saved_field1));
        saved_field1 = (u16)raw;
    }
    {
        register u32 raw asm("r0") = ReadUnitField(unit,3);
        saved_field3 = raw;
        asm("" : "+r"(raw) : "r"(saved_field3));
        saved_field3 = (u16)raw;
    }
    saved_field2=ReadUnitField(unit,2);
    asm("" : : "r"(saved_field2));
    saved_field2=(u16)saved_field2;
    identity_second=ReadIdentityPair(identity_index,&identity[0],&identity[1]);
    unit->field1=1;
    unit->field3=identity_second;
    unit->field2=identity[0];
    *output=CalculateIdentityValue(unit,selector);
    unit->field1=saved_field1;
    unit->field3=saved_field3;
    unit->field2=saved_field2;
    return 1;
}
