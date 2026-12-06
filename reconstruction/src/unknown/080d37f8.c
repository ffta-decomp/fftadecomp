typedef unsigned char u8;
typedef unsigned int u32;
extern u32 HasManagedTaskPayloadBitZero(void);
extern u32 HasManagedTaskPayloadBitOne(void);


/* Preserve two real queries and their short-circuit order, not one snapshot. */
u32 QueryBothManagedTaskPayloadBits(void)
    __asm__("SceneActionDependency_000D37F8");
u32 QueryBothManagedTaskPayloadBits(void)
{
    if ((u8)HasManagedTaskPayloadBitZero() != 0) {
        if ((u8)HasManagedTaskPayloadBitOne() != 0)
            return 1;
    }
    return 0;
}
