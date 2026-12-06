#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
typedef void (*MemoryClear)(void *, u32);

void ClearFirstWord(void *address) __asm__("SceneActionDependency_0000718C");
void ClearFirstWord(void *address)
{
    (*(MemoryClear *)ADDRESS_0836D4B8)(address, 4);
}
