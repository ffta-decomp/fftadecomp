#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/080D21A8.c; original notices retained, no additional license grant. */

/* Recovered from wowitsjack's parked attempt (Parked/080D21A8, 8f33d292bff).
 *
 * Complete [0x080D21A8, 0x080D2300): 344 bytes, 147 instructions.
 * Literal words at [0x080D227C, 0x080D2298) and [0x080D22BC, 0x080D22C0);
 * the halfword at 0x080D22BA is alignment.
 */

/* One 16-byte row of the table func_080CCA20 (src/080CCA20.c) indexes with
 * the same identifiers this function returns. */
typedef struct {
    u8 unknown_00[2];
    u16 flags;
    u8 unknown_04[12];
} ChoiceDescriptor;

extern const u16 g_table_08528E1C[][20];
extern const ChoiceDescriptor g_table_08528F34[];

u8 func_080C9540(u16 bitIndex);
u32 func_08002804(void);

u16 func_080D21A8(void)
{
    s32 lastGroup;
    s32 count;
    s32 group;
    s32 entry;
    s32 selected;
    u16 identifier;

    lastGroup = 0;
    if (func_080C9540(0x206))
        lastGroup = 1;
    if (func_080C9540(0x209))
        lastGroup = 2;
    if (func_080C9540(0x20C))
        lastGroup = 3;
    if (func_080C9540(0x211))
        lastGroup = 4;
    if (func_080C9540(0x215))
        lastGroup = 5;
    if (func_080C9540(0x21D))
        lastGroup = 6;

    count = 0;
    for (group = 0; group < lastGroup + 1; group++) {
        count++;
        for (entry = 0; entry < 20; entry++) {
            identifier = g_table_08528E1C[group][entry];
            if (g_table_08528F34[identifier].flags & 0x80)
                count++;
            if (g_table_08528F34[identifier].flags & 0x40)
                count++;
        }
    }

    selected = (s16)func_08002804() % count;
    for (group = 0; group < lastGroup + 1; group++) {
        if (selected == 0)
            return group + 0xAB;
        selected--;
        for (entry = 0; entry < 20; entry++) {
            identifier = g_table_08528E1C[group][entry];
            if (g_table_08528F34[identifier].flags & 0x80) {
                if (selected == 0)
                    return identifier;
                selected--;
            }
            if (g_table_08528F34[identifier].flags & 0x40) {
                if (selected == 0)
                    return identifier + 0x55;
                selected--;
            }
        }
    }
    return 0;
}
