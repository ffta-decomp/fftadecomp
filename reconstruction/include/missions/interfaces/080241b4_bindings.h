typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef signed char s8;
struct Scene {u8 state,gap1[13],return_early,gap15[24],timer,gap40[108];u16 flags;};
struct TaskSystem {u8 gap0[12];u8 *states;};
struct Keys {u8 gap0[7],flags;};
struct Node {u8 gap0[31];s8 direction;};
extern struct Scene gScene;extern struct TaskSystem gTasks;extern struct Keys gKeys;extern u16 gDisplayFlags;extern void *gPending;
extern u8 ReadSave(u16),ReadFlag(u16),PollEnter(void),PollExit(void),PollPrimary(void),PollSecondary(void),PollTransition(u8),PollTransitionOut(u8),PollAssets(void);
extern void InitializeScene(u8,int),RegisterTask(struct TaskSystem*,u8,void(*)(void*,u8*)),CallbackA(void*,u8*),CallbackB(void*,u8*),BeginEnter(void),FinishEnter(void),BeginExit(void),FinishExit(void),GetChoices(u8*,u8*),SetMode(u8),SetTransition(u8,u8),SetTransitionOut(u8,u8),PrepareAssets(void),FinishAssets(void),ClearAssets(void),SetSceneLayer(u8),SetSceneOverlay(u8),ResetNode(void*),ApplyNode(void*,u32,int,u32);
/* Actual machine035C2 LDRH R0/fullzeroextendedreturn; publicsemanticgetter unchanged. */
extern u32 ChoiceMask(u8);extern void *GetActor(void);extern struct Node *FindNode(void*,void*);extern void CpuSet(const void*,void*,u32);
