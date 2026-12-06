/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/080DBC94.c
 * Original SHA-256: 654a23be8a6059cf38458d42d5f31475804cf4dd2baab376530d51a39ca96e47
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target: 080DBC94, complete 64-byte Thumb function. */
void func_080DBD78(const Struct080DBD5C *source,
                   s16 *tile_x, s16 *tile_y, s16 *tile_z);
s32 func_0809D6BC(s8 x, s8 z);

u8 func_080DBC94(const Struct080DBD5C *source, u16 tile_x, u16 tile_z)
{
    s16 x, y, z;

    func_080DBD78(source, &x, &y, &z);
    return func_0809D6BC((s8)((u8)x - tile_x),
                         (s8)((u8)z - tile_z));
}
