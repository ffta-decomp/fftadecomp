typedef unsigned char u8;
struct LinkSelectionFlow {
    u8 fields_before_completion[76];
    u8 complete;
};
extern struct LinkSelectionFlow *gLinkSelectionFlow;
extern void SetSceneWindow(u8 x, u8 y, u8 width, u8 height);
extern void ResetSerialTransport(void);


/* Concrete scene terminal policy; transport and window mechanisms stay shared. */
void FinishLinkSelectionFlow(void)
{
    SetSceneWindow(0, 0, 0, 0);
    ResetSerialTransport();
    gLinkSelectionFlow->complete = 1;
}
