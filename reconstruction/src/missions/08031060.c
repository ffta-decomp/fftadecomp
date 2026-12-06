/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08031060.c
 * Original SHA-256: 8a562eb2f842b271e2cdfd9db2d70cff548cdeda2b1be47ce0d8672ef2cea29d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x78];
    u8 *pool;
    u8 unknown_7c[0x1c];
    void *buffer_98;
    u8 unknown_9c[0x978];
    u8 *row_a[3];
    u8 unknown_a20[0xc0];
    u8 *row_b[3];
    u8 unknown_aec[0xc0];
    u8 *row_c[3];
    u8 unknown_bb8[0x50];
    void *buffer_c08;
} RowSceneDisplayWorkspace;

typedef struct {
    u32 unknown_00;
    void *allocation;
} SceneDisplayAuxiliarySlotView;

extern u8 gSceneDisplayArenaStorage[] __asm__("g_state_0200F390");
extern u8 *gSceneDisplayArenaPool __asm__("data_0200F38C");
extern RowSceneDisplayWorkspace *gSceneDisplayWorkspace __asm__("g_state_03002810");
extern SceneDisplayAuxiliarySlotView gSceneDisplayAuxiliarySlot __asm__("data_03000E30");

u8 *InitializePool(u8 *storage, u32 bytes) __asm__("func_080070C8");
void *AllocatePoolBytes(void *owner, u32 bytes) __asm__("func_08007138");
u32 GetPoolAllocationSize(void *owner, const u8 *payload) __asm__("func_0800717C");
void BiosCpuSet(const void *source, void *destination, u32 control) __asm__("func_0814186C");

void InitializeSceneDisplayWorkspaceWithRows(void) __asm__("func_08031060");
void InitializeSceneDisplayWorkspaceWithRows(void)
{
    u16 state_zero;
    u16 *state_source;
    u16 allocation_zero[1];
    u16 slot_zero[1];

    gSceneDisplayArenaPool = InitializePool(gSceneDisplayArenaStorage, 0x100d0);
    gSceneDisplayWorkspace = AllocatePoolBytes(gSceneDisplayArenaPool, 0x7570);
    state_source = &state_zero;
    *state_source = 0;
    BiosCpuSet(state_source, gSceneDisplayWorkspace, 0x01003ab8);
    gSceneDisplayWorkspace->pool = gSceneDisplayArenaPool;
    gSceneDisplayWorkspace->buffer_98 = AllocatePoolBytes(gSceneDisplayArenaPool, 0x3040);
    allocation_zero[0] = 0;
    BiosCpuSet(allocation_zero, gSceneDisplayWorkspace->buffer_98, 0x01001820);
    gSceneDisplayAuxiliarySlot.allocation = AllocatePoolBytes(gSceneDisplayArenaPool, 0x740);
    slot_zero[0] = 0;
    BiosCpuSet(slot_zero, gSceneDisplayAuxiliarySlot.allocation, 0x010003a0);
    gSceneDisplayWorkspace->buffer_c08 = AllocatePoolBytes(gSceneDisplayArenaPool, 0x1c10);
    GetPoolAllocationSize(gSceneDisplayWorkspace->pool, gSceneDisplayWorkspace->buffer_98);
    gSceneDisplayWorkspace->row_a[0] = (u8 *)gSceneDisplayWorkspace + 0xf40;
    gSceneDisplayWorkspace->row_b[0] = (u8 *)gSceneDisplayWorkspace + 0x13f0;
    gSceneDisplayWorkspace->row_c[0] = (u8 *)gSceneDisplayWorkspace + 0x18a0;
    gSceneDisplayWorkspace->row_a[1] = (u8 *)gSceneDisplayWorkspace + 0x1d50;
    gSceneDisplayWorkspace->row_b[1] = (u8 *)gSceneDisplayWorkspace + 0x2330;
    gSceneDisplayWorkspace->row_c[1] = (u8 *)gSceneDisplayWorkspace + 0x2910;
    gSceneDisplayWorkspace->row_a[2] = (u8 *)gSceneDisplayWorkspace + 0x2ef0;
    gSceneDisplayWorkspace->row_b[2] = (u8 *)gSceneDisplayWorkspace + 0x4670;
    gSceneDisplayWorkspace->row_c[2] = (u8 *)gSceneDisplayWorkspace + 0x5df0;
}
