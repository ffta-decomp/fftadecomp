typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

struct SampleWave {
    u8 phase;
    u8 amplitude;
    u8 frame_step;
    u8 sample_step;
    const u8 *amplitudes;
    const u8 *steps;
};

struct SampleBuffer {
    u16 base;
    u8 first_sample;
    u8 last_sample;
    struct SampleWave primary;
    struct SampleWave secondary;
};

typedef char SampleBufferStride[sizeof(struct SampleBuffer) == 28 ? 1 : -1];
extern s16 RetailCall_08007a4c(u8 phase);


#define SAMPLE_COUNT 160

struct SampleOutput {
    u8 low : 8;
    u8 high : 8;
} __attribute__((packed));

typedef char SampleOutputSize[sizeof(struct SampleOutput) == 2 ? 1 : -1];

struct SampleLocals {
    u32 stride;
    u32 has_secondary;
    u32 primary_amplitude;
    u32 secondary_amplitude;
    u8 initial_last;
    u32 sample_index;
    u32 prefix_count;
};

/* The entry bound is a byte slot, not a volatile aggregate-member RMW. */
#define ENTRY_LAST(frame) (*(volatile u8 *)((volatile u8 *)&(frame) + \
    (u32)&((struct SampleLocals *)0)->initial_last))

void Buffer55_0000C804(struct SampleBuffer *buffer, volatile u8 *out, u8 stride)
{
    volatile struct SampleLocals saved;
    u32 base;
    register u32 base_word __asm__("r2");
    register u32 silent_gain __asm__("r1");
    u8 primary_phase, secondary_phase;
    unsigned int i;
    register unsigned int first __asm__("r0");
    register u32 last __asm__("r7");
    register volatile struct SampleLocals *snapshot_frame __asm__("r2");
    register u8 first_phase __asm__("r1");
    register u32 initial_enable __asm__("r2");
    register u32 entry_bound __asm__("r0");
    register volatile struct SampleLocals *entry_frame __asm__("r1");
    register u8 entry_byte __asm__("r1");
    register u8 live_last __asm__("r2");

    saved.stride = stride;
    secondary_phase = 0;
    silent_gain = 0;
    __asm__("" : "+l"(silent_gain));
    saved.secondary_amplitude = silent_gain;
    base_word = buffer->base;
    __asm__ volatile("" : : "l"(base_word), "l"(buffer));
    base = base_word;
    saved.has_secondary = buffer->secondary.amplitude != 0;
    {
        register u8 step __asm__("r0") = buffer->primary.frame_step;
        register u32 prior_phase __asm__("r7");
        __asm__ volatile("" : : "l"(step));
        __asm__("" : "=&l"(prior_phase) : "0"((u32)buffer->primary.phase), "l"(buffer), "l"(out));
        buffer->primary.phase = step + prior_phase;
    }
    saved.primary_amplitude = buffer->primary.amplitude;
    first_phase = *(volatile u8 *)&buffer->primary.phase;
    __asm__ volatile("" : : "l"(first_phase));
    primary_phase = first_phase;
    initial_enable = saved.has_secondary;
    __asm__ volatile("" : : "l"(initial_enable));
    if (initial_enable) {
        register u8 step __asm__("r0") = buffer->secondary.frame_step;
        register u32 prior_phase __asm__("r7");
        register u8 phase_after_store __asm__("r1");

        __asm__ volatile("" : : "l"(step));
        __asm__("" : "=&l"(prior_phase) : "0"((u32)buffer->secondary.phase), "l"(buffer), "l"(out));
        buffer->secondary.phase = step + prior_phase;
        saved.secondary_amplitude = *(volatile u8 *)&buffer->secondary.amplitude;
        phase_after_store = *(volatile u8 *)&buffer->secondary.phase;
        __asm__ volatile("" : : "l"(phase_after_store));
        secondary_phase = phase_after_store;
    }

    i = 0;
    first = buffer->first_sample;
    __asm__("" : "+l"(first));
    __asm__("" : "=&l"(last) : "0"((u32)buffer->last_sample), "l"(buffer), "l"(out), "l"(first));
    snapshot_frame = &saved;
    __asm__("" : "+l"(snapshot_frame));
    ENTRY_LAST(*snapshot_frame) = last;
    if (i < first) {
        u32 low = base & 0xff;
        u32 high = base >> 8;
        u8 primary_step;
        u8 secondary_step;
        register u32 prefix_limit __asm__("r7");

        saved.prefix_count = first;
        primary_step = buffer->primary.sample_step;
        secondary_step = buffer->secondary.sample_step;
        do {
            volatile struct SampleOutput *sample = (volatile struct SampleOutput *)out;
            sample->low = low;
            sample->high = high;
            primary_phase += primary_step;
            secondary_phase += secondary_step;
            out += saved.stride;
            i = (u8)(i + 1);
            __asm__("" : "=&l"(prefix_limit) : "0"(saved.prefix_count), "l"(buffer), "l"(out), "l"(i));
        } while (i < prefix_limit);
    }

    entry_frame = &saved;
    __asm__("" : "+l"(entry_frame));
    entry_byte = ENTRY_LAST(*entry_frame);
    __asm__ volatile("" : : "l"(entry_byte));
    entry_bound = (u32)entry_byte << 24;
    __asm__("" : "+l"(entry_bound));
    if (i <= (entry_bound >> 24)) {
        do {
            u32 modulation = 0;
            register u32 aligned_sum __asm__("r1");
            register int signed_modulation __asm__("r1");
            register u32 middle_base __asm__("r7");
            register u32 shifted_base __asm__("r0");
            volatile struct SampleOutput *output;
            register u32 use_secondary __asm__("r2");
            register u8 next_phase __asm__("r0");
            register u32 next_stride __asm__("r1");

            if (!buffer->primary.amplitudes) {
                int gain = saved.primary_amplitude;
                if (gain != 0) {
                    s16 sample;
                    register u8 phase_arg __asm__("r0");
                    phase_arg = primary_phase;
                    __asm__ volatile("" : : "l"(phase_arg));
                    saved.sample_index = i;
                    sample = RetailCall_08007a4c(phase_arg);
                    modulation = (u16)((sample * gain) >> 8);
                    i = saved.sample_index;
                }
            } else if (buffer->primary.amplitudes[i] != 0) {
                int sample;
                const u8 *amplitudes;
                register u8 phase_arg __asm__("r0");
                phase_arg = primary_phase;
                __asm__ volatile("" : : "l"(phase_arg));
                saved.sample_index = i;
                sample = RetailCall_08007a4c(phase_arg);
                amplitudes = buffer->primary.amplitudes;
                i = saved.sample_index;
                modulation = (u16)((sample * amplitudes[i]) >> 8);
            }

            use_secondary = saved.has_secondary;
            __asm__ volatile("" : : "l"(use_secondary));
            if (use_secondary) {
                s16 extra = 0;

                if (!buffer->secondary.amplitudes) {
                    int gain = saved.secondary_amplitude;
                    if (gain != 0) {
                        s16 sample;
                        register u8 phase_arg __asm__("r0");
                        phase_arg = secondary_phase;
                        __asm__ volatile("" : : "l"(phase_arg));
                        saved.sample_index = i;
                        sample = RetailCall_08007a4c(phase_arg);
                        extra = (sample * gain) >> 8;
                        i = saved.sample_index;
                    }
                } else if (buffer->secondary.amplitudes[i] != 0) {
                    int sample;
                    const u8 *amplitudes;
                    register u8 phase_arg __asm__("r0");
                    phase_arg = secondary_phase;
                    __asm__ volatile("" : : "l"(phase_arg));
                    saved.sample_index = i;
                    sample = RetailCall_08007a4c(phase_arg);
                    amplitudes = buffer->secondary.amplitudes;
                    i = saved.sample_index;
                    extra = (sample * amplitudes[i]) >> 8;
                }
                {
                    register u32 primary_part __asm__("r1") = (s16)modulation;
                    __asm__("" : "+l"(primary_part));
                    primary_part = (primary_part + extra) << 16;
                    __asm__("" : "+l"(primary_part));
                    modulation = primary_part >> 16;
                }
            }

            signed_modulation = (s16)modulation;
            __asm__ volatile("" : : "l"(signed_modulation));
            __asm__("" : "=l"(middle_base) : "0"(base));
            shifted_base = middle_base << 16;
            __asm__("" : "+l"(shifted_base));
            aligned_sum = (u32)(signed_modulation + ((int)shifted_base >> 16)) << 16;
            __asm__("" : "+l"(aligned_sum));
            output = (volatile struct SampleOutput *)out;
            /* Keep the working halfword and its low-byte extraction distinct. */
            modulation = aligned_sum >> 16;
            __asm__("" : "+r"(modulation));
            modulation &= 0xff;
            __asm__("" : "+r"(modulation));
            output->low = modulation;
            output->high = aligned_sum >> 24;
            next_phase = primary_phase + (buffer->primary.steps ? buffer->primary.steps[i] : buffer->primary.sample_step);
            __asm__ volatile("" : : "l"(next_phase));
            primary_phase = next_phase;
            if (saved.has_secondary) {
                next_phase = secondary_phase + (buffer->secondary.steps ? buffer->secondary.steps[i] : buffer->secondary.sample_step);
                __asm__ volatile("" : : "l"(next_phase));
                secondary_phase = next_phase;
            }
            next_stride = saved.stride;
            __asm__ volatile("" : : "l"(next_stride));
            out += next_stride;
            i = (u8)(i + 1);
            live_last = buffer->last_sample;
            __asm__ volatile("" : : "l"(live_last));
        } while (i <= live_last);
    }

    if (i < SAMPLE_COUNT) {
        register u32 mask __asm__("r1") = 0xff;
        register u32 suffix_base __asm__("r7");
        u32 low, high;

        __asm__("" : "=&l"(suffix_base) : "0"(base), "l"(out), "l"(i), "l"(mask));
        low = mask & suffix_base;
        high = suffix_base >> 8;

        do {
            volatile struct SampleOutput *sample = (volatile struct SampleOutput *)out;
            sample->low = low;
            sample->high = high;
            out += saved.stride;
            i = (u8)(i + 1);
        } while (i < SAMPLE_COUNT);
    }
}
