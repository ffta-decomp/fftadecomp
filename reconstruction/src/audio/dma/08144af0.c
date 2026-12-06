/* MP2K-family audio DMA tick, recovered from this original FFTA 60B span.
 * Vendor reference: vendor/pokeemerald/src/m4a_1.s::m4aSoundVSync.
 * FFTA restarts only DMA2; never copy the vendor's extra DMA1 writes.
 */
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h"
struct AudioDmaState {
    u32 ident;
    u8 counter;
    u8 unknown05[6];
    u8 period;
};
union DmaCountControl {
    u32 word;
    struct { u16 count, control; } halves;
};
struct AudioDmaRegisters {
    u32 source, destination;
    union DmaCountControl transfer;
};
typedef char DmaRegisterExtent[sizeof(struct AudioDmaRegisters)==12?1:-1];
/* Relative aliases describe original shared ROM addresses without emitting
 * any data. The owning neighbouring function retains both pool words. */
asm(".set .LSharedAudioPointerPoolRelative,Library42AudioDmaUpdate+0x29c\n"
    ".set .LSharedAudioMagicPoolRelative,Library42AudioDmaUpdate+0x2a0\n");
extern volatile struct AudioDmaRegisters gAudioDma2;
void Library42AudioDmaUpdate(void) __attribute__((naked));
void Library42AudioDmaUpdate(void)
{
    register struct AudioDmaState * volatile *slot asm("r0");
    register struct AudioDmaState *state asm("r0");
    register u32 magic asm("r2");
    register u32 ident_delta asm("r3");
    register s32 remaining asm("r1");
    /* Real ROM pool loads owned by the neighbouring routine. Only these
     * two instructions are here; the pool words remain external. Their
     * targets are the relative aliases above, originally 0x08144D8C and
     * 0x08144D90. No unused immediate input is needed for either LDR. */
    asm volatile ("ldr %0, .LSharedAudioPointerPoolRelative" : "=r"(slot));
    state=*slot;
    asm volatile ("ldr %0, .LSharedAudioMagicPoolRelative" : "=r"(magic));
    ident_delta=state->ident;
    asm("" : "+r"(ident_delta));
    ident_delta-=magic;
    if (ident_delta > 1u)
        goto finished;
    remaining=state->counter;
    /* Owned 6B counter guard: preserve SUB flags through the real byte
     * store and branch directly to the common incoming-LR return.
     * The memory output is precisely counter at offset4, not a fake
     * whole-memory clobber. Zero counter stores255 but compares full -1. */
    asm volatile ("sub %0, %0, #1\n\tstrb %0, [%2, #4]\n\tbgt .Laudio_dma_finished"
                  : "+r"(remaining), "=m"(state->counter)
                  : "r"(state) : "cc");
    state->counter=state->period;
    {
    register volatile struct AudioDmaRegisters *dma asm("r2")=&gAudioDma2;
    /* This actual base starts after the period reload, then feeds the
     * word read/reset and both final halfword writes. */
    asm("" : : "r"(dma));
    {
        register u32 repeat_word asm("r1")=dma->transfer.word;
        /* Thumb carry after shift7 is the original bit25 repeat test.
         * This owned two-instruction guard skips only the next MMIO store.
         * All live values across the edge remain state-independent. */
        asm volatile ("lsl %0, %0, #7\n\tbcc .Laudio_skip_dma_reset"
                      : "+r"(repeat_word) : : "cc");
        {
            register u32 reset_word asm("r1")=0x84400004u;
            asm("" : "+r"(reset_word));
            dma->transfer.word=reset_word;
        }
        asm volatile (".Laudio_skip_dma_reset:");
    }
    {
        register u32 control_value asm("r1");
        /* Define the real high control byte, then its full shifted word,
         * at the original consumers. Each store remains whole-u16. */
        control_value=0x04;
        asm("" : "+r"(control_value));
        control_value<<=8;
        asm("" : "+r"(control_value));
        *(volatile u16 *)((u8 *)dma+10)=control_value;
        control_value=0xB6;
        asm("" : "+r"(control_value));
        control_value<<=8;
        asm("" : "+r"(control_value));
        *(volatile u16 *)((u8 *)dma+10)=control_value;
    }
    }
finished:
    /* Original no-frame leaf returns through incoming LR. */
    asm volatile (".Laudio_dma_finished:\n\tbx lr");
}
