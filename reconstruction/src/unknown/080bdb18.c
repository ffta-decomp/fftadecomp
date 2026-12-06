extern void ResetBattleGrid(void *grid);
extern void ReleaseGameBlock(void *allocation);
/* Retail resets the owned grid before releasing the same allocation. */
void DestroyBattleGrid(void *grid)
{
    ResetBattleGrid(grid);
    ReleaseGameBlock(grid);
}
