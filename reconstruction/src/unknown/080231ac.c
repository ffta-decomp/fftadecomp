/* C09 selector80 delegates the three observed setup steps in order. */
extern void RestoreDisplayLayerState(void);
extern void ConfigureDisplayLayerBindings(void);
extern void RefreshDisplayRegisterShadow(void);



void RunBattleDisplaySetupSequence(void)
{
    RestoreDisplayLayerState();
    ConfigureDisplayLayerBindings();
    RefreshDisplayRegisterShadow();
}
