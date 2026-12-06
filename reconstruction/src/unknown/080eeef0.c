#define ADDRESS_08399978 0x08399978
#define ADDRESS_088EA550 0x088EA550

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
extern void PrepareAuthoredResource(const void *, u32, u32, u32, u32);
extern void *CreateDefinitionEffect(void *, const void *, u32, u32, const s16 *, void *);
void *RemainingBand43_000EEEF0(u32 raw_variant, void *record, void *parent)
{
    u32 variant = (u8)raw_variant;
    PrepareAuthoredResource((const void *)ADDRESS_088EA550, 6, 1, variant, 1);
    return CreateDefinitionEffect(record, (const void *)ADDRESS_08399978, 1, 2, (const s16 *)0, parent);
}
