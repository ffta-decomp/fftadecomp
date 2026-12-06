#include "abi/interfaces/0809a9a8_bindings.h"



void ApplyBattlePhaseContentPasses(void *content)
    __asm__("CoreFrontier_0009A9A8");

void ApplyBattlePhaseContentPasses(void *content)
{
    SortBattlePhaseContent(content);
    ApplyBattlePhaseStatePass(content);
}
