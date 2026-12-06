/* Original source snapshot and provenance are retained in this directory. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TaskNode TaskNode;
typedef struct TaskGroup TaskGroup;
typedef void (*TaskCallback)(TaskNode *, u16 *event, void *payload);
struct TaskNode {
    TaskCallback callback;
    TaskNode *previous;
    TaskNode *next;
    TaskNode *parent;
    TaskNode *first_child;
    u16 state;
    u16 phase;
};
struct TaskGroup {
    void *allocator;
    TaskNode *first_root;
    TaskNode *current;
    u16 phase;
};
extern void *Allocate_08007138(void *allocator, u32 bytes);
extern void Free_08007170(void *allocator, void *allocation);
extern void (*const gClearMemory)(void *, u32);
void RemoveTaskSubtree_080058A4(TaskGroup *group, TaskNode *root);
TaskNode *CreateTaskNode_08005954(TaskGroup *group, TaskCallback callback,
                                  u32 payload_size_argument,
                                  const u32 *event_template, TaskNode *parent);
void RunTaskTree_08005A24(TaskGroup *group);
typedef signed short s16;
union MovementCoordinateWord {
    u32 raw;
    struct { u16 value; u16 unknown_upper; } parts;
};
struct MovementPosition {
    union MovementCoordinateWord x;
    union MovementCoordinateWord y;
};
struct BattleMovementSnapshot {
    void *object;
    u8 mode;
    u8 unknown_05[7];
    struct MovementPosition position;
    struct MovementPosition previous;
    u8 unknown_1c[12];
};
typedef char BattleMovementSnapshotMustBe40Bytes[sizeof(struct BattleMovementSnapshot)==40?1:-1];
extern u8 ReadDefinitionReadiness(void);
extern u8 ReadMapCellPrimaryByte(u8, u8);
extern void ProjectBattlePoint(s16, s16, s16, u16 *, u16 *, u16 *);
extern void GetRelativeBattleCoordinates(s16, s16, u16 *, u16 *);
extern u32 StartBattleCameraMovement(s16, s16);
extern void DrawBattleMovementView(struct BattleMovementSnapshot *);
void SnapshotBattleMovementCoordinates(struct BattleMovementSnapshot *record)
{
    s16 projected_x;
    s16 projected_y;
    s16 projected_depth;
    if (ReadDefinitionReadiness() == 0) {
        projected_x = (record->position.x.parts.value << 5) + 16;
        projected_depth = (record->position.y.parts.value << 5) + 16;
        projected_y = ReadMapCellPrimaryByte((u8)record->position.x.parts.value,
                                           (u8)record->position.y.parts.value) << 4;
        ProjectBattlePoint(projected_x, projected_y, projected_depth,
                          (u16 *)&projected_x, (u16 *)&projected_y, (u16 *)&projected_depth);
        GetRelativeBattleCoordinates(projected_x, projected_y,
                                     (u16 *)&projected_x, (u16 *)&projected_y);
        StartBattleCameraMovement((s16)((u16)projected_x - 120),
                                 (s16)((u16)projected_y - 96));
        record->previous = record->position;
        if (record->mode == 4)
            DrawBattleMovementView(record);
    }
}
