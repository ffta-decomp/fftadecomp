/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CEA80.c
 * Original SHA-256: 8ec0d535066fa09e6e8262a84b2107175a6480de05649a72e91216a52273e6cc
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x98];
    u32 primary_random;
    u32 secondary_random;
    u16 index;
    u16 override_index;
    u8 unknown_A4[2];
    u8 values[2];
    u8 record_indices[3];
} SelectionState;

extern SelectionState g_state_020020D0;
typedef struct {
    u8 unknown_00[0x438];
    u16 count;
} CountView;

extern const CountView g_table_0854CD7C;
extern const u16 g_table_085273D8[][7];

u32 func_08002804(void);
void func_080C9574(u16 bitIndex, u16 enabled);
s32 func_080C7EA4(const void *object, u32 selector);
void func_080C9E00(void *object);

void func_080CEA80(u8 flag)
{
    u32 random_value = (s16)func_08002804();

    random_value |= func_08002804() << 16;
    if (flag) {
        u8 *record;
        u16 count;

        g_state_020020D0.primary_random = random_value;
        if (func_08002804() & 1)
            func_080C9574(0x5A5, 1);
        record = (u8 *)((u32)&g_state_020020D0 - 0x2050);
        count = g_table_0854CD7C.count;
        if (count != 0) {
            s32 remaining = count;
            do {
            if (*(const u8 *)g_table_085273D8[func_080C7EA4(record, 1)] == 0)
                func_080C9E00(record);
            remaining--;
            record += 0x108;
            } while (remaining != 0);
        }
    } else {
        g_state_020020D0.secondary_random = random_value;
        if (func_08002804() & 1)
            func_080C9574(0x5A6, 1);
    }
}
