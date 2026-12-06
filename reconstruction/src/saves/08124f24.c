#include "ffta/unsigned_types.h"
typedef signed int s32;
struct SceneRuntimeView { u8 unknown_00[148]; u16 flags; };
struct SaveProgressionView { u8 unknown_00[0x1f6c]; u16 counter; };
extern u8 SceneProgressionUnitBytes[] __asm__("g_state_02000080");
extern struct SceneRuntimeView gSceneRuntime __asm__("gSceneRuntimeBase");
extern struct SaveProgressionView gSaveProgression __asm__("gSaveData");
typedef char CounterOffset[((u32)&((struct SaveProgressionView*)0)->counter==0x1f6c)?1:-1];
extern void WriteSaveByte(u16,u8);
extern void SetGameFlag(u16,u16);
extern u8 ReadSaveByte(u16);
extern void RefreshProgressionContentPool(void);


extern u8 gEwramBase[];




void ApplySceneModeFourProgression(void) __asm__("CoreMutationDependency_00124F24");
void ApplySceneModeFourProgression(void)
{
    WriteSaveByte(6, 1);
    if (!(gSceneRuntime.flags & 128)) {
        u16 *counter;
        u8 *unit;
        u8 *counter_tail;
        s32 remaining;
        register u8 *save_base __asm__("r0");
        register u32 displacement __asm__("r2");
        SetGameFlag(69, 1);
        save_base = gEwramBase;
        displacement = 0x1f6c;
        __asm__("" : "+r"(save_base), "+r"(displacement));
        counter = (u16 *)(save_base + displacement);
        if (*counter <= 65534)
            ++*counter;
        if (*counter == 10 || *counter == 20)
            SetGameFlag(59, 1);
        RefreshProgressionContentPool();
        unit = SceneProgressionUnitBytes;
        remaining = 23;
        counter_tail = unit + 240;
        do {
            if (unit[4] != 0) {
                if (counter_tail[0] != 0)
                    --counter_tail[0];
                if (ReadSaveByte(13) != 1) {
                    u16 flags = *(u16 *)(unit + 40);
                    if (flags & 1) {
                        register u32 merged_flags __asm__("r0") = 128 | flags;
                        __asm__("" : "+r"(merged_flags));
                        *(u16 *)(unit + 40) = (u16)merged_flags;
                    }
                }
                counter_tail[17] = 0;
            }
            --remaining;
            counter_tail += 264;
            unit += 264;
        } while (remaining >= 0);
    }
}
