#define ADDRESS_03000ED0 0x03000ed0
extern void RetailCall_08003398(void);

void CoreDependency29_000231C0(void)
{
    unsigned char *state = (unsigned char *)ADDRESS_03000ED0;
    state[0] = 163;
    state[1] = 93;
    for (;;) {
        RetailCall_08003398();
    }
}
