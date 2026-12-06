typedef unsigned char u8;
struct BattleActionWorkspace {
    void *allocation_pool;
    void *source_context;
    void *owned_list;
    void *list_entry;
    u8 unaccessed_16[60];
    void *transient_allocation;
    void *records;
    u8 unaccessed_84[1416];
    u8 active;
};
typedef char BattleActionWorkspaceSize[(sizeof(struct BattleActionWorkspace) == 1504) ? 1 : -1];
extern struct BattleActionWorkspace gBattleActionWorkspace;
extern void ReleaseWorkspaceAllocation(void *pool, void *allocation);
extern void RemoveWorkspaceListEntry(void *list, void *entry);
extern void DestroyWorkspaceList(void *list);
extern void ClearWorkspaceRecordList(void *records);
extern void FreeWorkspaceRecordTree(void *records);
extern void DestroyWorkspaceRecordContainer(void *records);
extern void NotifyWorkspaceOwner(void);
void EndBattleActionWorkspace(void)
{
    struct BattleActionWorkspace *workspace = &gBattleActionWorkspace;
    ReleaseWorkspaceAllocation(workspace->allocation_pool, workspace->transient_allocation);
    workspace->transient_allocation = 0;
    workspace->active = 0;
    RemoveWorkspaceListEntry(workspace->owned_list, workspace->list_entry);
    DestroyWorkspaceList(workspace->owned_list);
    ClearWorkspaceRecordList(workspace->records);
    FreeWorkspaceRecordTree(workspace->records);
    DestroyWorkspaceRecordContainer(workspace->records);
    NotifyWorkspaceOwner();
}
