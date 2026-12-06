#include "abi/upstream/shubshub/headers-abf21d825bd8/movement_tile.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08097504.c; SHA256 939a5621d20b011490101761c1d3c0ae5efa9a51f1ace74cf1cade50fc760b69; original notices retained. */

extern u8 func_0801CC7C(u8 column, u8 row);
extern u8 func_0801CD08(u8 column, u8 row);

/* Complete [0x08097504, 0x080975DA): 214 bytes, 103 instructions.
 * Both result assignments define all of r0. The callers at 0x08098A36 and 0x08098B04
 * test the full returned word. */
s32 func_08097504(Actor *context, s8 column, s8 row, u8 range)
{
    u8 flags;

    if (range == 0) {
        if (context->unit->x != column || context->unit->y != row)
            return 0;
        return 1;
    }

    if (column < 0 || row < 0 || column > 15 || row > 15)
        return 0;
    if (!func_0801CC7C(column, row))
        return 0;

    flags = func_0801CD08(column, row);
    if (flags & 1)
        return 0;
    if (flags & 8)
        return 0;
    if (flags & 2) {
        s32 movement = context->unit->movement;
        s32 minimum_movement = 2;

        if (movement > 4)
            return 0;
        if (movement < minimum_movement)
            return 0;
    }

    if (!func_08149384(context->grid, column, row))
        return 0;
    if (func_081493AC(context->grid, column, row) > range)
        return 0;
    return 1;
}
