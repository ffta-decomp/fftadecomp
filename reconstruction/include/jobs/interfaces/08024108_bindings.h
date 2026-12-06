#include "ffta/unsigned_types.h"
struct TransitionCleanupAnchor {
    void *allocation;
    u8 unknown_04[122-4];
    u16 mode;
};
struct TransitionSaveFlags {
    u8 unknown_prefix[0x3c24];
    u32 pending_flags;
};
struct TransitionIwramControl {
    u8 unknown_prefix[7];
    u8 control;
};
struct TransitionTransientState {
    u8 unknown_prefix[150];
    u16 mode;
};
typedef char CleanupModeOffset[((u32)&((struct TransitionCleanupAnchor*)0)->mode==122)?1:-1];
typedef char PendingFlagOffset[((u32)&((struct TransitionSaveFlags*)0)->pending_flags==0x3c24)?1:-1];
typedef char TransientModeOffset[((u32)&((struct TransitionTransientState*)0)->mode==150)?1:-1];
extern struct TransitionCleanupAnchor gTransitionCleanup;
extern struct TransitionSaveFlags gTransitionSave;
extern struct TransitionIwramControl gTransitionIwram;
extern struct TransitionTransientState gTransitionTransient;
extern u16 gTransitionPaletteControl;
extern void ReleaseTransitionAllocation(void **);
extern void ReleaseTransitionResources(void);
extern void FinishTransitionCallbacks(void);
extern void ReleaseTransitionHeap(void);
/* Native mode3 writes reset markers then loops forever; preserve call CFG. */
extern void EnterTransitionResetLoop(void);
extern int IsTransitionDisplayActive(void);
extern void ClearTransitionDisplayWithFlag(u32);
extern u8 GetTransitionGameFlag(u16);
extern void SetTransitionDisplayValue(u16);
extern void SetTransitionDisplayValueHighBit(u16);
extern void CompactDeferredUnitRoster(void);
