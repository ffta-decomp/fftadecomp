#define ADDRESS_030008B0 0x030008b0
#define ADDRESS_03000990 0x03000990

typedef unsigned short u16;
typedef unsigned int u32;
struct SavedOptionsContext;
extern void InitializeSavedOptionsWorkingCopy(struct SavedOptionsContext *,
    const void *, const void *, u16, u32);


/* The original constructor receives these fixed resources and zero linked value. */
void InitializeDefaultSavedOptionsContext(struct SavedOptionsContext *context)
{
    InitializeSavedOptionsWorkingCopy(context, (const void *)ADDRESS_030008B0,
                                     (const void *)ADDRESS_03000990, 224, 0);
}
