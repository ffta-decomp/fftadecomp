/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081256D4.c
 * Original SHA-256: 2debcc9c7d38972aa2d6bef5c9fd035330010a1a69188c852b23d425375aeedf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x30];
} UnitSource;

typedef struct {
    u16 count;
    u8 unknown_02[2];
    UnitSource *sources;
    u8 unknown_08[0x20];
} UnitGroup;

typedef struct {
    u8 unknown_00[4];
    u8 active;
    u8 unknown_05[0xF3];
    u8 field_f8;
    u8 unknown_f9[0x0F];
} Unit;

extern UnitGroup data_0854CD54[];
extern Unit data_02002FC4[];
void func_080C9644(Unit *unit, UnitSource *source, u8 mode);
u8 func_080C95A8(u16 index);
u32 func_080C6858(Unit *units, s32 count);
void func_08121E08(u32 value);
void func_08124CE8(void);

/* 0x081256D4: 138 bytes, including both referenced literal words. */
void func_081256D4(u16 id)
{
    UnitGroup *group = &data_0854CD54[id];
    UnitSource *source = group->sources;
    s32 i;

    for (i = 0; i < group->count; i++, source++) {
        Unit *unit = data_02002FC4;
        s32 slot;

        for (slot = 0; slot < 12; slot++, unit++) {
            if (unit->active == 0)
                break;
        }
        func_080C9644(unit, source, 0);
        if (unit->active == 0x52)
            unit->field_f8 = 0;
    }

    if (func_080C95A8(13) == 1) {
        func_08121E08(func_080C6858(data_02002FC4, 12));
    } else {
        func_08124CE8();
    }
}
