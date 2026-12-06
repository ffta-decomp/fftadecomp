typedef unsigned short u16;

extern void RetailCall_08000438(void);
extern void RetailCall_080006d0(void);
extern void RetailCall_08000718(void);
extern void RetailCall_08000788(void);
extern void RetailCall_080007c8(void);
extern void RetailCall_080008e0(void);
extern void RetailCall_08000d08(void);
extern void RetailCall_080012bc(void);
extern void RetailCall_0800216c(void);
extern void RetailCall_0813bbb8(void);
extern void RetailCall_08144af0(void);
extern void RetailCall_081451b4(void);
extern void RetailCall_08147288(void);
extern void RetailCall_08147a44(void);

/* The original callback owns a four-byte R7/LR prologue and six-byte return. */
#define READ_READY() ({     register volatile u16 *address asm("r0") = (volatile u16 *)0x03000e10;     register unsigned int value asm("r1") = *address;     asm("" : "+r"(value) : "r"(address));     value; })

__attribute__((naked)) void StartupIrq59_000004B0(void)
{
    asm volatile("push {r7, lr}\n\tmov r7, sp");
    RetailCall_08144af0();
    RetailCall_080006d0();
    RetailCall_08000d08();
    RetailCall_080007c8();
    RetailCall_08000438();
    if (READ_READY() == 0) {
        RetailCall_08000718();
        RetailCall_08147a44();
    }
    RetailCall_080012bc();
    RetailCall_080008e0();
    RetailCall_0800216c();
    {
        register volatile u16 *destination asm("r0");
        register volatile u16 *source asm("r1");
        register unsigned int count asm("r2");
        register unsigned int incremented asm("r1");
        /* Original discarded literal load at 080004E4, literal at 08000528. */
        asm volatile("ldr r1, [pc, #64]" : : : "r1");
        destination = (volatile u16 *)0x03000eb4;
        asm("" : "+r"(destination));
        source = (volatile u16 *)0x03000eb4;
        asm("" : "+r"(source) : "r"(destination));
        count = *source;
        asm("" : "+r"(count) : "r"(destination));
        incremented = count + 1;
        asm("" : "+r"(incremented) : "r"(destination));
        count = incremented;
        asm("" : "+r"(count) : "r"(destination));
        *destination = count;
    }
    RetailCall_0813bbb8();
    RetailCall_08000788();
    RetailCall_081451b4();
    if (READ_READY() == 0)
        RetailCall_08147288();
    {
        register volatile u16 *ready asm("r0") = (volatile u16 *)0x03000e10;
        register unsigned int previous asm("r1") = *ready;
        register unsigned int clear_mask asm("r2");
        register unsigned int cleared asm("r2");
        register unsigned int set_mask asm("r3");
        register unsigned int stored asm("r2");
        asm("" : "+r"(previous) : "r"(ready));
        clear_mask = 0;
        asm("" : "+r"(clear_mask) : "r"(ready), "r"(previous));
        previous &= clear_mask;
        asm("" : "+r"(previous) : "r"(ready));
        cleared = previous;
        asm("" : "+r"(cleared) : "r"(ready));
        set_mask = 1;
        asm("" : "+r"(set_mask) : "r"(ready), "r"(cleared));
        previous = cleared;
        asm("" : "+r"(previous) : "r"(ready), "r"(set_mask));
        previous |= set_mask;
        asm("" : "+r"(previous) : "r"(ready));
        stored = previous;
        asm("" : "+r"(stored) : "r"(ready));
        *ready = stored;
    }
    asm volatile("pop {r7}\n\tpop {r0}\n\tbx r0");
}
