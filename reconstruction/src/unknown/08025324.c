#define ADDRESS_0200F438 0x0200f438U
#define ADDRESS_0836D4B8 0x0836d4b8U

typedef unsigned int u32;
typedef struct TaskGroup TaskGroup;
typedef struct SceneTaskStorage {
    unsigned char unknown[32];
    TaskGroup *group;
    void *allocation;
} SceneTaskStorage;
extern void *AllocateGlobalPoolBytes(u32 amount);
extern TaskGroup *CreateTaskGroup(void *storage, u32 amount);
extern void CallClearViaR2(void *storage, u32 amount, void (*clear)(void *, u32));

#define CURRENT_STORAGE (*(SceneTaskStorage **)ADDRESS_0200F438)
#define CLEAR_CALLBACK (*(void (**)(void *, u32))ADDRESS_0836D4B8)
void InitializeSceneTaskStorage(u32 amount) __asm__("SceneRegisteredRoot_00025324");
void InitializeSceneTaskStorage(u32 amount)
{
    unsigned char *allocation = AllocateGlobalPoolBytes(amount);
    u32 storage_bytes;
    CURRENT_STORAGE = (SceneTaskStorage *)allocation;
    {
        register void (**clear_cell)(void *, u32) __asm__("r0") = (void (**)(void *, u32))ADDRESS_0836D4B8;
        register u32 clear_amount __asm__("r1") = 1160;
        /* Defined call operands: retain the original cell/count setup before
           dereferencing the callback; the retained count remains ordinary C. */
        __asm__("" : "+r"(clear_cell), "+r"(clear_amount));
        storage_bytes = clear_amount;
        {
            register void (*clear)(void *, u32) __asm__("r2") = *clear_cell;
            /* Capture callback before call argument R0 replaces clear_cell. */
            __asm__("" : "+r"(clear));
            CallClearViaR2(allocation, clear_amount, clear);
        }
    }
    CURRENT_STORAGE->allocation = allocation;
    CURRENT_STORAGE->group = CreateTaskGroup(allocation + storage_bytes, amount - 1160);
}
