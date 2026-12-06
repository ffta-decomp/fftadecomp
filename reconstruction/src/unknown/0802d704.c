typedef unsigned short u16;
struct TaskNode;
extern void WriteTaskState(struct TaskNode *, u16);

/* C09 requests this state; actual destruction belongs to the real task. */
void RequestUnitTaskClose(struct TaskNode *task)
{
    WriteTaskState(task, 0x103);
}
