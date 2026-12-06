typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
extern s32 RetailCall_081426b8(s32 numerator, s32 denominator);
extern s16 RetailCall_08007a60(u8 angle);
void Source52_00087660(const u16 *source, u16 *destination,
 u8 divisor, u8 multiplier)
{
 u16 distance;
 u16 i;
 distance = 32 - (RetailCall_08007a60(
  RetailCall_081426b8(64, divisor) * multiplier) >> 3);
 for (i = 0; i < 16; ++i, ++source) {
  *destination++ = (*source & 31) * (32 - distance) / 32
   | ((((*source >> 5) & 31) * (32 - distance) / 32) << 5)
   | ((((*source >> 10) & 31) * (32 - distance) / 32) << 10);
 }
}
