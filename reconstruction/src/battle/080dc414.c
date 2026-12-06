/* Target 0x080DC414..0x080DC498, 132 bytes including the literal at 0x080DC494:
 * 70b581b0041c0d1c1206160e00f096ff69466a460132bdf7ebfb011c281c34f783ff
 * 68460178281c34f76cfe684601300178281c34f76afe201c00f07fffbdf7cffb011c
 * 09040914281c34f777fe201cbdf7d4fb0006000eff2e08d04001084a801871018918
 * 102265f0f6f9301c01060916281c34f75afe01b070bc01bc0047603a0003
 */
#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080DC414.c; SHA256 73d200317cd560a6bf87e1934639de3399bc0fd15d465f36bbd36fda73133cce; upstream contributors; original notices retained; no additional license grant inferred. */

struct ActorResourceOwnerView;

extern u16 gDefinitionPaletteRows[][16] __asm__("data_03003A60");

extern void *DefinitionRecordIdentity(void *object) __asm__("func_080DD350");
extern u32 ReadActorResourceFlags(const struct ActorResourceOwnerView *owner, u8 *first, u8 *second) __asm__("func_08099C04");
extern u16 ReadActorHandleValue16(void *object) __asm__("func_08099BF4");
extern void SetDefinitionObjectWord04AndFlags06(void *object, u32 value) __asm__("func_0801133C");
extern void SetDefinitionObjectOption(void *object, u8 value) __asm__("func_08011118");
extern void SetDefinitionSecondaryOption(void *object, u8 value) __asm__("func_08011120");
extern void SetHandleHalfword44(void *object, s16 value) __asm__("func_08011150");
extern u8 ReadActorPaletteIndex(const void *object) __asm__("func_08099C10");
extern void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");
extern void SetHandleByte43(void *object, s8 value) __asm__("func_08011140");

enum DefinitionPaletteSelection { DEFINITION_PALETTE_KEEP_SOURCE = 0xFF };

/* An inlined copy of func_080DBD30 (src/080DBD30.c). */
static inline u32 ReadDefinitionActorResourceFlags(void *object, u8 *first, u8 *second)
{
    return ReadActorResourceFlags(DefinitionRecordIdentity(object), first, second);
}

/* An inlined copy of func_080DBD48 (src/080DBD48.c). */
static inline u16 ReadDefinitionActorHandleValue16(void *object)
{
    return ReadActorHandleValue16(DefinitionRecordIdentity(object));
}

void CopyActorResourceToDefinitionObject(void *source, void *destination, u8 palette) __asm__("func_080DC414");
void CopyActorResourceToDefinitionObject(void *source, void *destination, u8 palette)
{
    u8 first;
    u8 second;
    u8 current;

    SetDefinitionObjectWord04AndFlags06(destination, ReadDefinitionActorResourceFlags(source, &first, &second));
    SetDefinitionObjectOption(destination, first);
    SetDefinitionSecondaryOption(destination, second);
    SetHandleHalfword44(destination, ReadDefinitionActorHandleValue16(source));
    current = ReadActorPaletteIndex(source);
    if (palette != DEFINITION_PALETTE_KEEP_SOURCE) {
        BiosCpuSet(gDefinitionPaletteRows[current], gDefinitionPaletteRows[palette], 16);
        current = palette;
    }
    SetHandleByte43(destination, current);
}
