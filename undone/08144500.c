typedef unsigned int u32;
typedef unsigned long long u64;

u32 MultiplyUnsignedHighWord(u32 left, u32 right)
{
    return (u32)(((u64)left * (u64)right) >> 32);
}
