typedef unsigned int u32;
extern void *AllocateGameBlock(u32 bytes);
extern void ResetBattleGrid(void *grid);
/* Preserve the allocation while reset executes; retail has no NULL branch. */
void *CreateBattleGrid(void)
{
    void *grid = AllocateGameBlock(0x4504);
    ResetBattleGrid(grid);
    return grid;
}
