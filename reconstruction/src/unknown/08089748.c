

#include "symbol-map/unknown_rom.h"
extern int RetailCall_081426b8(int numerator, int denominator);
void CoreGlobal36_00089748(u16 *buffer, unsigned maximumInput, unsigned currentInput, unsigned baseInput)
{
    u16 maximum = maximumInput;
    u16 current = currentInput;
    u16 base = baseInput;
    u16 *output = buffer;
    u16 cursor;
    u16 index;
    int tileBase;
    const u8 *table;
    if (!current)
        cursor = 0;
    else if (maximum <= current)
        cursor = 20;
    else
        cursor = RetailCall_081426b8(19 * current, maximum) + 1;
    cursor *= 5;
    *output++ = base + 54;
    for (index = 0; index <= 4; index++, cursor++) {
        table = (const u8 *)data_08393E0F;
        tileBase = base + 54;
        *output++ = table[cursor] + tileBase;
    }
    *output = base + 0x436;
}
