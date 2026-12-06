#define ADDRESS_020100C8 0x020100c8

struct UnitTransition;
unsigned int PollTransition(struct UnitTransition *) __asm__("RetailCall_080baee8");
unsigned char CoreFrontier_000BC7FC(void)
{
    return (unsigned char)PollTransition((struct UnitTransition *)ADDRESS_020100C8);
}
