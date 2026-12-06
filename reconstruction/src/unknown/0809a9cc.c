#include "abi/interfaces/0809a9cc_bindings.h"



void VisitBattlePhaseContextList16(struct BattlePhaseContext *context)
    __asm__("CoreFrontier_0009A9CC");

void VisitBattlePhaseContextList16(struct BattlePhaseContext *context)
{
    struct WordVisitor visitor;
    WordCallback callback;

    callback = CoreRegion30_0009ADDC;
    visitor.argument = 0;
    visitor.callback = callback;
    VisitLinkedNodes(context->list_owner_at_16, VisitListOwnerWord, &visitor);
}
