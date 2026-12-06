typedef unsigned short u16;
typedef unsigned int u32;
extern u32 ReadCurrentSelectionWord(void);
extern int RemoveFirstPendingIdentifier(u16 identifier);
extern void *AllocateOperationContext(u32 byte_length);
extern void CompactPendingHalfwordsAndDispatch(void *context);
extern void FreeOperationContext(void *context);
extern void RefreshPendingIdentifierList(unsigned char mode);


/* Dedicated selected-ID transaction. Preserve the LOW16 selection, unconditional
 * compaction/continuation, and allocation lifetime across the real dispatch.
 * Related pointer-record deletion uses a different size/mode and stays separate. */
void IsolatedCore57_0004D840(void)
{
    void *context;
    RemoveFirstPendingIdentifier((u16)ReadCurrentSelectionWord());
    context = AllocateOperationContext(98);
    CompactPendingHalfwordsAndDispatch(context);
    FreeOperationContext(context);
    RefreshPendingIdentifierList(5);
}
