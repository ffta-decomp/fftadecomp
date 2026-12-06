extern unsigned char gBattleActionWorkspace[];
extern void *GetGameAllocationPool(void);
extern void *GetBattleActionRegistry(void);
extern void *GetBattleRegistryContextAt8(void *registry);
extern void InitializeBattleActionWorkspace(void *workspace, void *pool, void *context);
void BeginBattleActionWorkspace(void)
{
    void *workspace = gBattleActionWorkspace;
    void *pool = GetGameAllocationPool();
    void *registry = GetBattleActionRegistry();
    void *context = GetBattleRegistryContextAt8(registry);
    InitializeBattleActionWorkspace(workspace, pool, context);
}
