#define ADDRESS_0200F8C0 0x0200f8c0
#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned char u8;
typedef unsigned int u32;
struct ResultWorkspace {
    u8 unknown00[193];
    u8 count;
    u8 unknown194[74];
};
typedef void (*ClearMemory)(void *, u32);
extern void PopulateResultWorkspace(void *, struct ResultWorkspace *);


/* The phase controller consumes a null pointer for an empty result workspace. */
struct ResultWorkspace *BuildBattleResultWorkspace(void *source)
{
    ClearMemory *clear_cell = (ClearMemory *)ADDRESS_0836D4B8;
    struct ResultWorkspace *workspace = (struct ResultWorkspace *)ADDRESS_0200F8C0;
    (*clear_cell)(workspace, 268);
    PopulateResultWorkspace(source, workspace);
    if (workspace->count == 0)
        return 0;
    return workspace;
}
