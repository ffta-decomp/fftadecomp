#include "ffta/unsigned_types.h"
typedef signed char s8;
struct RosterSceneRoot {
    u8 unknown_0000[0x43a];
    u8 field_043a; /* Meaning tentative; native entry stores 3. */
    u8 unknown_043b[0x44c - 0x43b];
    u8 pending_state;
    u8 unknown_044d[2];
    u8 dispatch_state;
    u8 unknown_0450[0x95e - 0x450];
    s8 field_095e; /* Native entry clears bit 0. */
    u8 unknown_095f[0xc1e - 0x95f];
    u8 field_0c1e; /* Native entry sets all eight bits. */
    u8 unknown_0c1f[0x2c38 - 0xc1f];
    u8 saved_working_region[80];
};
#define CHECK_OFFSET(name, field, offset) typedef char name[((u32)&((struct RosterSceneRoot *)0)->field == offset) ? 1 : -1]
CHECK_OFFSET(RosterPendingOffset, pending_state, 0x44c);
CHECK_OFFSET(RosterDispatchOffset, dispatch_state, 0x44f);
CHECK_OFFSET(RosterBackupOffset, saved_working_region, 0x2c38);
struct RosterTaskGroup;
typedef void (*RosterContinuation)(void); /* Stored addresses only; not an invocation ABI. */
extern struct RosterSceneRoot *gRosterSceneRoot;
extern u8 gRosterWorkingRegion[80];
extern u8 gRosterInterruptState;
extern void *gRosterObjectHandles[2];
extern struct RosterTaskGroup gRosterPrimaryGroup;
extern struct RosterTaskGroup gRosterSecondaryGroup;
extern u8 gRosterTaskMemory[];
extern u8 gRosterTaskStates[];
extern void *CopyRosterBytes(void *, const void *, u32);
extern void SetupRosterMode(u32);
extern void TeardownRosterMode(u32);
extern void ResetRosterInterruptState(void);
extern void InitializeRosterDisplay(void);
extern void InitializeRosterDisplayLists(void);
extern void ResetRosterObjectRange(void *, u32);
extern void ConfigureRosterLayout(void);
extern void WriteRosterSceneSaveByte(u16, u8);
extern void InitializeRosterTaskGroup(struct RosterTaskGroup *, void *, void *, u32);
extern void AttachRosterContinuation(struct RosterTaskGroup *, u32, RosterContinuation);
extern void AdvanceRosterTaskGroup(struct RosterTaskGroup *, u32);
extern void ClearRosterTaskGroup(struct RosterTaskGroup *);
extern void RemoveRosterContinuation(struct RosterTaskGroup *, u32);
extern void EnableRosterInterruptState(void);
extern void CompactPersistentRoster(void);
extern void RequestRosterReturnScene(u32);
extern void RosterMainContinuation(void);
extern void RosterEmptyContinuation(void);
extern void RosterDetailContinuation(void);
extern void RosterAuxiliaryContinuation(void);
extern void RosterInputContinuation(void);
extern void RosterSecondaryFirst(void);
extern void RosterSecondarySecond(void);
