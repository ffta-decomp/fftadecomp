typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
struct StoryCleanupState {
    u8 unknown_prefix[180];
    /* Role tentative; native opcode clears this byte before unit cleanup. */
    u8 cleanup_flag;
};
extern struct StoryCleanupState gStoryCleanup;
extern void ClearStoryUnitFlags(void);
extern void CommitStoryUnitPropertyFlags(void);
extern void CommitOccupiedUnitCountFlag(void);
extern void RefreshStoryUnitValues(void *,s32);
