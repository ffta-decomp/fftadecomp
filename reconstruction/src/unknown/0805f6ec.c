#include "ffta/types.h"

typedef struct TaskNode TaskNode;

typedef struct {
    u8 unknown_00[12];
    TaskNode *preview_task;
} MissionMenuPanel;

typedef union {
    u16 phase;
    u32 aligned_storage[7];
} PreviewEvent;

enum {
    PREVIEW_CLOSE = 0x0103
};

typedef char PreviewEventSize[sizeof(PreviewEvent) == 28 ? 1 : -1];

extern u32 InvokeTaskCallback(TaskNode *node, void *event);

void CoreRegion30_0005F6EC(MissionMenuPanel *panel)
    ;

void CoreRegion30_0005F6EC(MissionMenuPanel *panel)
{
    PreviewEvent event;

    /* The close branch uses only the phase halfword. */
    event.phase = PREVIEW_CLOSE;
    InvokeTaskCallback(panel->preview_task, &event);
}
