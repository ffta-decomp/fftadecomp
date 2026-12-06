#include "ffta/unsigned_types.h"
extern u8 *gChoiceContext;
extern u8 gSavedExchangePayload[];
extern void RequestPolicyMode(u16);
extern void InitializePayloadPlan(void *,const void *,u16,u8);

void StartMultiplayerSavedPayload(void)
{
    u8 *state;
    void *plan;
    u8 mode;
    register const void *payload __asm__("r1");
    RequestPolicyMode(1);
    state=gChoiceContext;
    plan=state+108;
    payload=gSavedExchangePayload;
    __asm__("" : "+r"(payload));
    mode=0;
    if (*(u32 *)(state+88)==0) mode=1;
    InitializePayloadPlan(plan,payload,8,mode);
    *(u16 *)gChoiceContext=45;
}
