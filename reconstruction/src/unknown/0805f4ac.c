typedef signed short s16;
struct MenuContextPrefix { void *parent; };
extern struct MenuContextPrefix *gMenuContext;
extern void *GetParentPanelData(void *);
extern unsigned QueryPanelDecision(void *);

int QueryMenuPanelStatus(void)
{
    if(gMenuContext==0 || gMenuContext->parent==0) return -1;
    return (s16)QueryPanelDecision(GetParentPanelData(gMenuContext->parent));
}
