#include "ffta/unsigned_types.h"
struct SavedOptionContext { u16 state; };
extern struct SavedOptionContext *SavedOptionsContext;
extern void InitializeSavedOptionCells(void);
extern u32 AdvanceSavedOptionMenu(void);
extern void ReleaseSavedOptionMenu(void);


u32 RunSavedOptions(void)
{
    if (SavedOptionsContext == 0)
        return 1;
    switch (SavedOptionsContext->state) {
    case 0:
        InitializeSavedOptionCells();
        SavedOptionsContext->state = 1;
        break;
    case 1:
        if ((u8)AdvanceSavedOptionMenu() != 0)
            SavedOptionsContext->state = 2;
        break;
    case 2:
        ReleaseSavedOptionMenu();
        return 1;
    }
    return 0;
}
