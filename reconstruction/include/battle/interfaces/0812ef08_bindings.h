typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
struct UnitIdentity { u8 unknown00[4]; u8 field1; u8 field2; u8 field3; };
struct IdentityPair { u16 field2; u16 field3; };
extern const struct IdentityPair identity_pairs[];
extern u32 ReadUnitField(const void *,u8);
extern u16 CalculateIdentityValue(const struct UnitIdentity *,u8 *);
