/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0808F804.c
 * Original SHA-256: 151466a33e6ab997db962ee43202aecc84866490a59ad0771af0403f61c8edca
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: 0x0808F804, complete 68-byte Thumb function. */
typedef struct FlaggedValue {
    u32 flags;
    u8 unknown_04[0x24];
    u32 value;
} FlaggedValue;

typedef struct CallbackPosition {
    s16 x;
    s16 y;
    u16 state;
} CallbackPosition;

typedef u32 (*PositionCallback)(u32 value, s16 x, s16 y, u8 first, u8 second);
extern PositionCallback g_object_08394028;

u32 func_08021DA8(const FlaggedValue *object, u8 *first, u8 *second);

void func_0808F804(const FlaggedValue *object, CallbackPosition *position)
{
    u8 first;
    u8 second;
    u32 value = func_08021DA8(object, &first, &second);

    if (value) {
        if (g_object_08394028(value, position->x, position->y,
                              first, second) == 1)
            position->state = 1;
    }
}
