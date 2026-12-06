typedef unsigned char u8;
extern u8 gSharedPanelState;
/* Numeric modes remain neutral; callers save/restore this panel state. */
void SetSharedPanelState(u8 state) { gSharedPanelState=state; }
