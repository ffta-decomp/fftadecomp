struct PubPanelPrefix {void *group;void *allocation;};
extern struct PubPanelPrefix *gPubPanel;
extern void PanelGroupOperation05A24(void*) asm("RetailCall_08005A24");
extern void PanelGroupOperation05B18(void*) asm("RetailCall_08005B18");
extern void PanelGroupOperation05C34(void*) asm("RetailCall_08005C34");
extern void ReleasePanelAllocation(void*) asm("RetailCall_08022854");
void ClosePubPanelStorage(void) asm("SceneRegisteredRoot_0005F414");
void ClosePubPanelStorage(void)
{
    struct PubPanelPrefix *initial=gPubPanel;
    if(initial) {
        void *allocation=initial->allocation;
        PanelGroupOperation05A24(initial->group);
        PanelGroupOperation05B18(gPubPanel->group);
        PanelGroupOperation05C34(gPubPanel->group);
        ReleasePanelAllocation(allocation);
        gPubPanel=0;
    }
}
