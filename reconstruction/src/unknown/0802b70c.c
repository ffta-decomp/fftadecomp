#include "ffta/unsigned_types.h"
struct UnitRecord;
struct TaskNode;
struct TaskGroup;
struct UnitTaskRequest {
    u16 operation;
    u16 unused2;
    struct UnitRecord *unit;
    u8 unknown8[12];
    u16 flags;
    u8 unknown22[6];
};
struct UnitTaskContextView {
    struct TaskGroup *group;
    u32 unknown4;
    struct TaskNode *primary;
    struct TaskNode *secondary;
    u8 unknown16[897];
    u8 pending;
};
struct UnitTaskRingRecord;
typedef u32 (*UnitTaskCallback)(struct TaskNode *, u16 *, u8 *);
extern struct UnitTaskContextView *gUnitTaskContext;
extern void PrepareUnitTaskDisplay(void *ignored_request);
extern struct UnitTaskRingRecord *TakeUnitTaskRingRecord(void);
extern void ApplyUnitTaskVisualBuffer(struct UnitTaskRingRecord *);
extern u16 ReadTaskState(struct TaskNode *);
extern void WriteTaskState(struct TaskNode *, u16);
extern u32 InvokeTaskCallback(struct TaskNode *, const struct UnitTaskRequest *);
extern struct TaskNode *CreateTaskNode(struct TaskGroup *, UnitTaskCallback, u32,
                                       const u32 *, struct TaskNode *);
extern u32 PrimaryUnitTask(struct TaskNode *, u16 *, u8 *);
extern u32 SecondaryUnitTask(struct TaskNode *, u16 *, u8 *);
;
typedef char request_size_check[sizeof(struct UnitTaskRequest)==28?1:-1];
typedef char request_flags_check[(u32)&((struct UnitTaskRequest *)0)->flags==20?1:-1];
typedef char pending_offset_check[(u32)&((struct UnitTaskContextView *)0)->pending==913?1:-1];
/* Separate branch continuations and every post-callback global/task reload
 * are part of this unit-task transaction. Unassigned request bytes stay so. */
struct TaskNode *CreateOrReuseUnitTask(struct UnitRecord *unit, u16 flags)
{
    u32 primary_flags = flags;
    u32 task_state;
    struct TaskNode *task;
    struct UnitTaskRingRecord *visual;
    struct UnitTaskRequest request;
    request.unit = unit;
    request.flags = flags;
    /* Actual callee ignores R0; the original caller still supplies this value. */
    PrepareUnitTaskDisplay(&request);
    if (flags & 1) {
        if (gUnitTaskContext->pending != 0) {
            visual = TakeUnitTaskRingRecord();
            TakeUnitTaskRingRecord();
            ApplyUnitTaskVisualBuffer(visual);
            gUnitTaskContext->pending = 0;
        }
        task = gUnitTaskContext->secondary;
        if (task != 0) {
            task_state = ReadTaskState(task);
            if ((flags & 32) && task_state == 0x102) {
                request.operation = 0x10a;
                InvokeTaskCallback(gUnitTaskContext->secondary, &request);
                WriteTaskState(gUnitTaskContext->secondary, 0x10b);
            } else {
                request.operation = 0;
                InvokeTaskCallback(gUnitTaskContext->secondary, &request);
                WriteTaskState(gUnitTaskContext->secondary, 0x10d);
            }
        } else {
            gUnitTaskContext->secondary = CreateTaskNode(gUnitTaskContext->group, SecondaryUnitTask,
                                  1576, (const u32 *)&request, task);
        }
        return gUnitTaskContext->secondary;
    } else {
        task = gUnitTaskContext->primary;
        if (task != 0) {
            task_state = ReadTaskState(task);
            if ((primary_flags & 32) &&
                (task_state == 0x102 || task_state == 0x10c)) {
                request.operation = 0x10a;
                InvokeTaskCallback(gUnitTaskContext->primary, &request);
                WriteTaskState(gUnitTaskContext->primary, 0x10b);
            } else {
                request.operation = 0x104;
                InvokeTaskCallback(gUnitTaskContext->primary, &request);
                WriteTaskState(gUnitTaskContext->primary, 0x10d);
            }
        } else {
            gUnitTaskContext->primary = CreateTaskNode(gUnitTaskContext->group, PrimaryUnitTask,
                                  1576, (const u32 *)&request, task);
        }
        return gUnitTaskContext->primary;
    }
}
