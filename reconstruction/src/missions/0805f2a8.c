#include "missions/interfaces/0805f2a8_bindings.h"

enum MissionResultMessageState {
    MISSION_RESULT_START_MESSAGE = 0,
    MISSION_RESULT_WAIT_MESSAGE = 1,
    MISSION_RESULT_MESSAGE_FINISHED = 255
};

enum MissionResultMessage {
    MISSION_RESULT_MESSAGE_EMPTY = 82,
    MISSION_RESULT_MESSAGE_PRESENT = 83
};

/* Terminal result-message policy; parent handles subsequent scene dispatch. */
u32 PollMissionContinuation(void) __asm__("SceneRegisteredRoot_0005F2A8");
u32 PollMissionContinuation(void)
{
    ResultContext *entry_context = gResultContext;
    u8 has_result;
    u32 message;
    switch (entry_context->state) {
    case MISSION_RESULT_START_MESSAGE:
        has_result = HasMissionResult();
        message = MISSION_RESULT_MESSAGE_EMPTY;
        if (has_result != 0)
            message = MISSION_RESULT_MESSAGE_PRESENT;
        entry_context->message = message;
        ResetDialogStatus();
        StartResultMessage(gResultContext->message);
        gResultContext->state = MISSION_RESULT_WAIT_MESSAGE;
        break;
    case MISSION_RESULT_WAIT_MESSAGE:
        if ((u16)PollDialogCompletion() != 0) {
            CloseDisplay(0, 0, 0, 0);
            gResultContext->selected_scene = 167;
            gResultContext->state = MISSION_RESULT_MESSAGE_FINISHED;
            return 1;
        }
        break;
    }
    return 0;
}
