typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct TaskNode;
typedef u32 (*TaskCallback)(struct TaskNode*,u16*,void*);
extern TaskCallback GetDefinitionTaskCallback(struct TaskNode*);
extern s16 *GetDefinitionTaskPayload(struct TaskNode*);
extern u32 GetDefinitionTaskState(struct TaskNode*);
extern u32 AdvanceDefinitionTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceDefinitionPointTransition(struct TaskNode*,u16*,void*);
extern u32 AdvanceAlternateDefinitionTransition(struct TaskNode*,u16*,void*);
u32 IsDefinitionTransitionComplete(struct TaskNode*) __asm__("RemainingBand43_000D6478");
u32 IsDefinitionTransitionComplete(struct TaskNode *task)
{
    TaskCallback callback=GetDefinitionTaskCallback(task);
    if(callback==AdvanceDefinitionTransition || callback==AdvanceDefinitionPointTransition) {
        s16 *state=GetDefinitionTaskPayload(task);
        if(*state>2)return 1;
    }else if(callback==AdvanceAlternateDefinitionTransition) {
        if((u16)GetDefinitionTaskState(task)>259)return 1;
    }
    return 0;
}
