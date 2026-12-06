/* Fill byte-paired samples from an eight-byte state, with a prefix and tail.
 * Empty ASM operands constrain initialized C values at original lifetime phases;
 * they emit no instructions. In particular, r7 is never explicitly bound.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct WaveFillState {
    u16 base;
    u8 prefix_count;
    u8 last_wave_index;
    u8 phase;
    u8 amplitude;
    u8 phase_advance;
    u8 phase_step;
};

extern s32 RetailCall_08007a4c(u32 index);

void Buffer55_0000C720(struct WaveFillState *input_state, volatile u8 *input_destination,
    u32 input_stride)
{
    register struct WaveFillState *state asm("r6") = input_state;
    register volatile u8 *incoming_destination asm("r1") = input_destination;
    register u32 incoming_stride asm("r2") = input_stride;
    volatile u8 *destination;
    u32 stride;
    register u32 base asm("r9");
    u32 amplitude;
    u8 phase;
    u8 index;
    register u32 prefix_count asm("r0");
    register u32 initial_wave_end asm("r1");

    /* Capture actual incoming arguments before preserving destination/stride. */
    asm("" : "+r"(state), "+r"(incoming_destination), "+r"(incoming_stride));
    destination = incoming_destination;
    stride = (u8)incoming_stride;
    base = state->base;
    asm("" : "+r"(base));
    {
        register u32 advance asm("r0") = state->phase_advance;
        register u32 old_phase asm("r1");
        asm("" : "+r"(advance));
        old_phase = *(volatile u8 *)&state->phase;
        asm("" : "+r"(old_phase));
        *(volatile u8 *)&state->phase = advance + old_phase;
    }
    {
        register u32 loaded_amplitude asm("r2") = state->amplitude;
        asm("" : "+r"(loaded_amplitude));
        amplitude = loaded_amplitude;
    }
    /* The ordinary RAM byte is reloaded through the live context after its store. */
    asm("" : "+r"(state));
    phase = state->phase;
    index = 0;
    prefix_count = state->prefix_count;
    asm("" : "+r"(prefix_count));
    if (index < prefix_count) {
        register u32 low_byte asm("r1") = 0xff;
        register u32 projected_base asm("r2") = base;
        register u32 high_byte asm("r12");
        register u32 captured_count asm("r3");
        u32 phase_step;
        asm("" : "+r"(low_byte), "+r"(projected_base));
        low_byte &= projected_base;
        asm("" : "+r"(low_byte));
        projected_base >>= 8;
        high_byte = projected_base;
        asm("" : "+r"(high_byte));
        captured_count = prefix_count;
        asm("" : "+r"(captured_count));
        /* Prefix count and step are snapshots even if destination aliases state. */
        phase_step = state->phase_step;
        do {
            (void)destination[0];
            destination[0] = low_byte;
            (void)destination[1];
            destination[1] = high_byte;
            phase = (u8)(phase + phase_step);
            destination += stride;
            ++index;
        } while (index < captured_count);
    }
    initial_wave_end = state->last_wave_index;
    asm("" : "+r"(initial_wave_end));
    if (index <= initial_wave_end) {
        register u32 captured_amplitude asm("r3") = amplitude;
        u32 wave_amplitude;
        s32 signed_base;
        register u32 wave_base asm("r2");
        register s32 normalized_base asm("r0");
        asm("" : "+r"(captured_amplitude));
        wave_amplitude = captured_amplitude;
        wave_base = base;
        asm("" : "+r"(wave_base));
        normalized_base = (s16)wave_base;
        asm("" : "+r"(normalized_base));
        signed_base = normalized_base;
        do {
            register u32 adjustment asm("r2") = 0;
            register s32 signed_adjustment asm("r0");
            register u32 shifted_value asm("r0");
            register u32 low_byte asm("r2");
            if (wave_amplitude != 0) {
                s32 sample = (s16)RetailCall_08007a4c(phase);
                register u32 shifted_product asm("r0") =
                    (u32)(sample * (s32)wave_amplitude) << 8;
                asm("" : "+r"(shifted_product));
                adjustment = shifted_product >> 16;
            }
            asm("" : "+r"(adjustment));
            signed_adjustment = (s16)adjustment;
            asm("" : "+r"(signed_adjustment));
            shifted_value = ((u32)signed_adjustment + (u32)signed_base) << 16;
            low_byte = shifted_value >> 16;
            asm("" : "+r"(low_byte) : "r"(shifted_value));
            low_byte &= 0xff;
            asm("" : "+r"(low_byte) : "r"(shifted_value));
            (void)destination[0];
            destination[0] = low_byte;
            shifted_value >>= 24;
            asm("" : "+r"(shifted_value));
            (void)destination[1];
            destination[1] = shifted_value;
            /* Middle step and bound are reloaded after the output writes. */
            phase = (u8)(phase + state->phase_step);
            destination += stride;
            ++index;
        } while (index <= state->last_wave_index);
    }
    if (index < 160) {
        register u32 low_byte asm("r1") = 0xff;
        register u32 high_byte asm("r2") = base;
        asm("" : "+r"(low_byte), "+r"(high_byte));
        low_byte &= high_byte;
        asm("" : "+r"(low_byte));
        high_byte >>= 8;
        asm("" : "+r"(high_byte));
        do {
            (void)destination[0];
            destination[0] = low_byte;
            (void)destination[1];
            destination[1] = high_byte;
            destination += stride;
            ++index;
        } while (index < 160);
    }
}
