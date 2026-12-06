#include "ffta/unsigned_types.h"
struct PanelDescriptor { u8 opaque0[20]; u16 selector; u16 slot; u32 opaque24; };
struct MenuPanelContext { void *parent; void *opaque4; void *panels[2]; u8 flags[2]; };
extern struct MenuPanelContext *MenuPanelContext_0200F44C;
extern void func_0806094C(void *);
extern void *CreateTaskNode_08005954(void *,void (*)(void *),unsigned,const struct PanelDescriptor *,unsigned);
void CreateMenuPanel(u8 selector)
{
    struct PanelDescriptor descriptor;
    struct MenuPanelContext *context;
    void *child;
    int slot;
    if(MenuPanelContext_0200F44C->panels[0]==0) slot=0;
    else if(MenuPanelContext_0200F44C->panels[1]==0) slot=1;
    else for(;;) {}
    descriptor.selector=selector;
    descriptor.slot=slot;
    child=CreateTaskNode_08005954(MenuPanelContext_0200F44C->parent,func_0806094C,152,&descriptor,0);
    context=MenuPanelContext_0200F44C;
    context->panels[slot]=child;
    context->flags[slot]=0;
}
