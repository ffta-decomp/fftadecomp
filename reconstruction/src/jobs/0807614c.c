#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;

extern const u16 gPreviewTemplate[];
extern u8 gTileRenderers[];
extern u8 *gPreviewContext;
extern void CopyPreviewTemplate(const u16 *, u16 *, u32, u32);
extern u16 *GetPreviewTilePosition(u32, u32, s32, s32);
/* The existing renderer consumes LOW16 of each of its six numeric inputs. */
extern void RenderPreviewNumber(u16 *, u32, u32, u32, u32, u32, u32);
extern u32 ReadDisplayedMove(const u8 *) __asm__("ReadUnitEquipmentValue16");
extern u32 ReadDisplayedJump(u8 *) __asm__("RefreshAndReadUnitDerivedByte");
extern u32 ReadDisplayedEvasion(const u8 *) __asm__("ReadUnitEquipmentValue15");
extern u32 ReadDisplayedWeaponAttack(const u8 *) __asm__("GetUnitStat20Capped");
extern u32 ReadDisplayedWeaponDefense(const u8 *) __asm__("GetUnitStat22Capped");
extern u32 ReadDisplayedMagicPower(const u8 *) __asm__("GetUnitStat24Capped");
extern u32 ReadDisplayedMagicResistance(const u8 *) __asm__("GetUnitStat26Capped");
extern u32 ReadDisplayedSpeed(const u8 *) __asm__("ReadUnitEquipmentValue14");



#define PREVIEW_PREVIOUS_MOVE_OFFSET 0x1cec
#define PREVIEW_PREVIOUS_JUMP_OFFSET 0x1cee
#define PREVIEW_PREVIOUS_EVASION_OFFSET 0x1cf0
#define PREVIEW_PREVIOUS_WEAPON_ATTACK_OFFSET 0x1cf8
#define PREVIEW_PREVIOUS_WEAPON_DEFENSE_OFFSET 0x1cfa
#define PREVIEW_PREVIOUS_MAGIC_POWER_OFFSET 0x1cfc
#define PREVIEW_PREVIOUS_MAGIC_RESISTANCE_OFFSET 0x1cfe
#define PREVIEW_PREVIOUS_SPEED_OFFSET 0x1d00

/* Each row is a distinct original call sequence. Only the unsigned value is
 * printed; its signed LOW16 projection is used for the comparison attribute. */
#define ROW_VALUES \
    register u32 shifted __asm__("r0"); \
    s32 previous; \
    s32 comparison; \
    u32 value; \
    u32 attributes; \
    register u32 output_value __asm__("r3"); \
    u16 *destination

#define READ_ROW(GETTER, OFFSET) \
    shifted = (u32)GETTER(unit) << 16; \
    __asm__("" : "+r"(shifted)); \
    previous = *(s16 *)(gPreviewContext + (OFFSET)); \
    value = shifted >> 16; \
    comparison = (s32)shifted >> 16; \
    attributes = 0xa000; \
    if (previous <= comparison) { \
        attributes = 0xd000; \
        if (previous < comparison) \
            attributes = 0x8000; \
    }

#define GLOBAL_STRIDE_ROW(GETTER, OFFSET, X, Y, BASE, DIGITS) do { \
    ROW_VALUES; \
    register u8 *renderer __asm__("r1"); \
    register u32 output_stride __asm__("r1"); \
    READ_ROW(GETTER, OFFSET); \
    destination = GetPreviewTilePosition(3, 1, X, Y); \
    renderer = gTileRenderers; \
    __asm__("" : "+r"(renderer)); \
    output_stride = renderer[268]; \
    __asm__("" : "+r"(output_stride)); \
    output_value = value; \
    __asm__("" : "+r"(output_value)); \
    RenderPreviewNumber(destination, output_stride, BASE, output_value, \
                        DIGITS, 0, attributes); \
} while (0)

#define FIXED_STRIDE_ROW(GETTER, OFFSET, X, Y, BASE, DIGITS) do { \
    ROW_VALUES; \
    READ_ROW(GETTER, OFFSET); \
    destination = GetPreviewTilePosition(0, 1, X, Y); \
    output_value = value; \
    __asm__("" : "+r"(output_value)); \
    RenderPreviewNumber(destination, 32, BASE, output_value, DIGITS, 0, attributes); \
} while (0)

void RenderEquipmentPreviewStats(u8 *) __asm__("CoreScene34_0007614C");

void RenderEquipmentPreviewStats(u8 *unit)
{
    register const u16 *source __asm__("r0") = gPreviewTemplate;
    register u8 *renderer __asm__("r1");

    __asm__("" : "+r"(source));
    renderer = gTileRenderers;
    __asm__("" : "+r"(renderer));
    CopyPreviewTemplate(source, *(u16 **)(renderer + 256), 192, 254);

    GLOBAL_STRIDE_ROW(ReadDisplayedMove, PREVIEW_PREVIOUS_MOVE_OFFSET, 6, 1, 100, 1);
    FIXED_STRIDE_ROW(ReadDisplayedJump, PREVIEW_PREVIOUS_JUMP_OFFSET, 6, 9, 120, 1);
    GLOBAL_STRIDE_ROW(ReadDisplayedEvasion, PREVIEW_PREVIOUS_EVASION_OFFSET, 12, 2, 120, 3);
    GLOBAL_STRIDE_ROW(ReadDisplayedWeaponAttack, PREVIEW_PREVIOUS_WEAPON_ATTACK_OFFSET, 11, 4, 120, 3);
    GLOBAL_STRIDE_ROW(ReadDisplayedWeaponDefense, PREVIEW_PREVIOUS_WEAPON_DEFENSE_OFFSET, 11, 6, 100, 3);
    FIXED_STRIDE_ROW(ReadDisplayedMagicPower, PREVIEW_PREVIOUS_MAGIC_POWER_OFFSET, 11, 14, 120, 3);
    GLOBAL_STRIDE_ROW(ReadDisplayedMagicResistance, PREVIEW_PREVIOUS_MAGIC_RESISTANCE_OFFSET, 11, 9, 100, 3);
    FIXED_STRIDE_ROW(ReadDisplayedSpeed, PREVIEW_PREVIOUS_SPEED_OFFSET, 11, 17, 120, 3);
}
