#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"

struct AiActionEvaluationContext {
    void *source_context;
    void *selected_candidate;
    void *primary_actors;
    void *alternate_actors;
    u16 primary_count;
    u16 alternate_count;
    void *subcontext;
    u8 remaining_state[80];
};
typedef char AiEvaluationContextSize[(sizeof(struct AiActionEvaluationContext) == 104) ? 1 : -1];
typedef void (*ClearAiEvaluationBytes)(void *, u32);
extern void ReleaseAiEvaluationSubcontext(void *subcontext);
extern void ReleaseAiEvaluationBytes(void *context);


void ReleaseAiActionEvaluationContext(struct AiActionEvaluationContext *context)
    __asm__("CoreRegion30_000C53F8");

/* Preserve the nested context until its existing release helper has consumed it. */
void ReleaseAiActionEvaluationContext(struct AiActionEvaluationContext *context)
{
    ReleaseAiEvaluationSubcontext(context->subcontext);
    (*(ClearAiEvaluationBytes *)ADDRESS_0836D4B8)(context, 104);
    ReleaseAiEvaluationBytes(context);
}
