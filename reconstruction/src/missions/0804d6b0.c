/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0804D6B0.c
 * Original SHA-256: b70df2b0dc1fe397fa0584c32feb76bc5c2292184cf206745be5b44652e5319e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

enum SelectionFlowCapacity { SELECTION_FLOW_RETURN_STATE_COUNT = 8 };

enum SelectionFlowState {
    SELECTION_FLOW_CONSUME_MODE3 = 5,
    SELECTION_FLOW_CONSUME_MODE8 = 7,
    SELECTION_FLOW_INSTALL_SLOT3_CALLBACK = 9,
    SELECTION_FLOW_CONSUME_MODE4 = 11,
    SELECTION_FLOW_CONSUME_MODE5 = 16,
    SELECTION_FLOW_CONSUME_MODE6 = 20,
    SELECTION_FLOW_CREATE_SECOND_TASK = 23,
    SELECTION_FLOW_WAIT_SELECTED_CHILDREN = 24,
    SELECTION_FLOW_FINISH = 26,
};

enum SelectionFlowChildMask {
    SELECTION_FLOW_SECOND_CHILD = 2,
    SELECTION_FLOW_FIRST_AND_SECOND_CHILDREN = 3,
    SELECTION_FLOW_ALL_CHILDREN = 7
};

typedef struct {
    u8 unknown_00;
    u8 child_mask;
    u8 second_task_selection;
    u8 unknown_03[5];
    u16 state;
    u16 return_depth;
    u16 return_states[SELECTION_FLOW_RETURN_STATE_COUNT];
} SelectionFlowContinuationPrefix;

extern SelectionFlowContinuationPrefix *gSelectionFlow __asm__("data_0201F544");
extern void RequestSelectionChildrenPhase64(u8 child_mask) __asm__("func_0804D5AC");

/* Complete [0x0804D6B0, 0x0804D7E8): 312 bytes. */
void ConfigureSelectionFlowForChoice(s16 choice_mode) __asm__("func_0804D6B0");
void ConfigureSelectionFlowForChoice(s16 choice_mode)
{
    switch (choice_mode) {
    case -1:
        RequestSelectionChildrenPhase64(SELECTION_FLOW_ALL_CHILDREN);
        gSelectionFlow->state = SELECTION_FLOW_FINISH;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_FINISH;
        gSelectionFlow->state = SELECTION_FLOW_WAIT_SELECTED_CHILDREN;
        break;
    case 1:
        RequestSelectionChildrenPhase64(SELECTION_FLOW_SECOND_CHILD);
        gSelectionFlow->second_task_selection = 3;
        gSelectionFlow->state = SELECTION_FLOW_CONSUME_MODE3;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CONSUME_MODE3;
        gSelectionFlow->state = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->state = SELECTION_FLOW_WAIT_SELECTED_CHILDREN;
        break;
    case 2:
        RequestSelectionChildrenPhase64(SELECTION_FLOW_FIRST_AND_SECOND_CHILDREN);
        gSelectionFlow->second_task_selection = 8;
        gSelectionFlow->state = SELECTION_FLOW_CONSUME_MODE8;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CONSUME_MODE8;
        gSelectionFlow->state = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->state = SELECTION_FLOW_WAIT_SELECTED_CHILDREN;
        break;
    case 3:
        RequestSelectionChildrenPhase64(SELECTION_FLOW_ALL_CHILDREN);
        gSelectionFlow->state = SELECTION_FLOW_INSTALL_SLOT3_CALLBACK;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_INSTALL_SLOT3_CALLBACK;
        gSelectionFlow->state = SELECTION_FLOW_WAIT_SELECTED_CHILDREN;
        break;
    case 4:
        RequestSelectionChildrenPhase64(SELECTION_FLOW_SECOND_CHILD);
        gSelectionFlow->second_task_selection = 4;
        gSelectionFlow->state = SELECTION_FLOW_CONSUME_MODE4;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CONSUME_MODE4;
        gSelectionFlow->state = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->state = SELECTION_FLOW_WAIT_SELECTED_CHILDREN;
        break;
    case 5:
        RequestSelectionChildrenPhase64(SELECTION_FLOW_SECOND_CHILD);
        gSelectionFlow->second_task_selection = 5;
        gSelectionFlow->state = SELECTION_FLOW_CONSUME_MODE5;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CONSUME_MODE5;
        gSelectionFlow->state = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->state = SELECTION_FLOW_WAIT_SELECTED_CHILDREN;
        break;
    case 6:
        RequestSelectionChildrenPhase64(SELECTION_FLOW_SECOND_CHILD);
        gSelectionFlow->second_task_selection = 6;
        gSelectionFlow->state = SELECTION_FLOW_CONSUME_MODE6;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CONSUME_MODE6;
        gSelectionFlow->state = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->return_states[gSelectionFlow->return_depth++] = SELECTION_FLOW_CREATE_SECOND_TASK;
        gSelectionFlow->state = SELECTION_FLOW_WAIT_SELECTED_CHILDREN;
        break;
    }
}
