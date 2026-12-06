typedef unsigned int u32;

extern u32 SelectionValueForIndex(u32 index, u32 mode);


u32 CoreRegion30_000601A4(u32 ignored_context, u32 selection_index)
{
    (void)ignored_context;
    return SelectionValueForIndex(selection_index, 0);
}
