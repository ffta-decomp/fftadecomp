typedef unsigned short u16;
struct ActionDecision;
unsigned int AdvanceDecision(struct ActionDecision *,u16,u16) __asm__("RetailCall_080b5a08");
unsigned int CoreFrontier_000B7E08(struct ActionDecision *record,unsigned int first,unsigned int second)
{
    return AdvanceDecision(record,(u16)first,(u16)second);
}
