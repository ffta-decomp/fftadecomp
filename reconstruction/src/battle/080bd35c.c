/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080BD35C.c
 * Original SHA-256: ffa545a34500ce003691f7c0b58f53c248450826826b1886c12cae6c74fa32be
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

enum BattleRayCoordinateLimit { BATTLE_RAY_MAX_COORDINATE = 15 };

typedef struct {
    void *unit;
} BattleRayActorPrefix;

extern BattleRayActorPrefix *FindBattleActorAtUnitCoordinates(void *actor_context, s8 x, s8 y) __asm__("func_08099644");
extern u8 UnitHasStateE8Bit40(void *unit) __asm__("func_080CD92C");
extern u8 UnitField19IsZero(void *unit) __asm__("func_080C8280");

static inline u8 BattleRayPassesUnitStateChecks(void *actor_context, s8 x, s8 y, s8 step_x,
                              s8 step_y, s8 length)
{
    s8 step_index;

    for (step_index = 0; step_index < length; step_index++, x += step_x, y += step_y) {
        BattleRayActorPrefix *entry;

        if (x < 0 || y < 0 || x > BATTLE_RAY_MAX_COORDINATE || y > BATTLE_RAY_MAX_COORDINATE)
            return 0;
        entry = FindBattleActorAtUnitCoordinates(actor_context, x, y);
        if (entry == 0)
            return 0;
        if (!UnitHasStateE8Bit40(entry->unit) && !UnitField19IsZero(entry->unit))
            return 0;
    }
    return 1;
}

/* 0x080BD35C..0x080BD7D2: 1142 bytes. */
u8 AnyBattleRayPassesUnitStateChecks(void *actor_context, s8 x, s8 y, s8 length) __asm__("func_080BD35C");
u8 AnyBattleRayPassesUnitStateChecks(void *actor_context, s8 x, s8 y, s8 length)
{
    s8 half_length = length >> 1;

    if (BattleRayPassesUnitStateChecks(actor_context, x - half_length, y, 1, 0, length))
        return 1;
    if (BattleRayPassesUnitStateChecks(actor_context, x, y, 1, 0, length))
        return 1;
    if (BattleRayPassesUnitStateChecks(actor_context, x, y - half_length, 0, 1, length))
        return 1;
    if (BattleRayPassesUnitStateChecks(actor_context, x, y, 0, 1, length))
        return 1;
    if (BattleRayPassesUnitStateChecks(actor_context, x - half_length, y - half_length, 1, 1, length))
        return 1;
    if (BattleRayPassesUnitStateChecks(actor_context, x, y, 1, 1, length))
        return 1;
    if (BattleRayPassesUnitStateChecks(actor_context, x + half_length, y - half_length, -1, 1, length))
        return 1;
    if (BattleRayPassesUnitStateChecks(actor_context, x, y, -1, 1, length))
        return 1;
    return 0;
}
