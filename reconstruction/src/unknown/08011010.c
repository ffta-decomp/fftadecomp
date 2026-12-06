/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define func_08011010 Source52_00011010
/* 0x08011010, 4 bytes: 80897047. */
struct State08011010 {
    unsigned char unknown_00[0x0C];
    unsigned short field_0C;
};

unsigned short func_08011010(const struct State08011010 *state)
{
    return state->field_0C;
}
