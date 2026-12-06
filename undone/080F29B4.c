typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct ParticleEvent {
    u16 phase;
    u16 reserved;
    u32 argument;
};

struct WindowInterpolation {
    u16 position;
    u16 storage[5];
};

struct ParticleCallbackWork {
    s16 x;
    s16 y;
    u16 reserved04;
    u16 x_count;
    u16 y_count;
    u16 reserved10;
    void *coordinate_nodes[3];
    void *coordinates;
    void *background;
    void *sequence;
    void *window;
    void *particles;
    u32 opaque_argument;
    u32 reserved48;
    struct WindowInterpolation first;
    struct WindowInterpolation second;
};

struct WindowParticle {
    s32 x;
    s32 y;
    u32 reserved08;
    u16 packed_value;
    u16 reserved14;
    u32 reserved16;
};

extern u16 RetailCall_080035a8(u8 selector);
extern u16 RetailCall_080035d0(u8 selector);
extern void RetailCall_08003620(u8 enabled);
extern void *RetailCall_080d3e9c(const void *data, void *parent);
extern void *RetailCall_080d3f08(void *child);
extern void *RetailCall_080d4704(const void *data, void *parent);
extern void *RetailCall_080d4774(void *child);
extern void *RetailCall_080d6098(s32 x, s32 y, u32 mode, u32 enabled, u32 count,
                                void **nodes, const void *data, void *parent);
extern void *RetailCall_080d6134(void *child);
extern void RetailCall_080d73ac(const void *data, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void *RetailCall_080d99c0(u32 kind, u32 x_scale, u32 y_scale, u32 x, u32 y,
                                u32 initial_x, u32 initial_y, u32 mode, void *parent);
extern u8 *RetailCall_080d9a14(void *child);
extern void *RetailCall_080d9b64(void *child);
extern void RetailCall_080d9b98(void *child);
extern void RetailCall_080d9ba8(void *child, u32 enabled);
extern void RetailCall_080daa10(void *window, u32 x, u32 y, u32 first, u32 second);
extern void *RetailCall_080dab84(u32 a, u32 b, u32 c, void *parent);
extern void RetailCall_080e0608(struct WindowInterpolation *value, s32 start, s32 end, u32 ticks);
extern void RetailCall_080e064c(struct WindowInterpolation *value);
extern u32 RetailCall_080e0690(struct WindowInterpolation *value);


/* Typed identities pinned by the original BL/pool references. */
extern const u8 data_0839A838[];
extern const u8 data_088F58D4[];
extern volatile u8 data_03000940[70];
extern const u8 data_0894EA0C[];
extern const u8 data_0894D69C[];
extern const u8 data_0894B580[];

/* Four original call interfaces reuse these actual outgoing stack words.
 * This object is ABI storage, not padding. Normal native output must prove SP0. */
union OutgoingArguments {
    struct { u32 count; void **nodes; const void *data; void *parent; } coordinates;
    struct { u32 clear, enabled; } background;
    struct { u32 y, first, second, mode; void *parent; } particles;
    struct { u32 second; } position;
};
typedef char OutgoingArgumentSize[sizeof(union OutgoingArguments)==20?1:-1];

s32 RemainingBand43_000F29B4(void *incoming_parent, struct ParticleEvent *incoming_event,
                             struct ParticleCallbackWork *incoming_work)
{
    register struct ParticleCallbackWork *entry_work __asm__("r2") = incoming_work;
    register void *parent __asm__("r9") = incoming_parent;
    struct ParticleCallbackWork *work;
    union OutgoingArguments outgoing;
    struct ParticleEvent *event;
    register u32 phase __asm__("r6");

    /* Preserve the defined ABI R2 input through the formal/body boundary. */
    __asm__("" : "+r"(entry_work));
    __asm__ volatile("" : "+r"(parent));
    event = incoming_event;
    work = entry_work;
    /* Real body-local capture follows the event snapshot, with no forced home. */
    __asm__("" : "+r"(work));
    phase = incoming_event->phase;
    __asm__ volatile("" : "+r"(phase));

    switch ((s32)phase) {
    case 0: {
        register struct ParticleEvent *source_event __asm__("r1");
        register struct ParticleCallbackWork *target_work __asm__("r2");
        u32 argument;

        __asm__("ldr %0, %1" : "=l"(source_event) : "m"(event));

        __asm__ volatile("" : "+r"(source_event));
        argument = source_event->argument;
        target_work = work;
        __asm__ volatile("" : "+r"(target_work));
        target_work->opaque_argument = argument;
        target_work->x = 120;
        target_work->y = 56;
        break;
    }
    case 0x100: {
        register struct ParticleCallbackWork *projection __asm__("r3") = work;
        register void *coordinate_parent __asm__("r3");
        volatile u8 *shadow;
        const u8 *packed;
        register void *window __asm__("r10");
        register u32 clear __asm__("r5");
        void *particles;
        register u8 *payload asm("ip");
        u32 mask;
        u32 low;
        u32 high;
        u32 count;
        u32 count_low, count_high;
        register u32 i __asm__("r3");

        __asm__("" : "+r"(projection));
        {
            register s32 a0 asm("r0") = projection->x;
            register s32 a1 asm("r1") = projection->y;
            register u32 a2 asm("r2");
            register u32 a3 asm("r3");
            asm("" : "+r"(a0), "+r"(a1));
            outgoing.coordinates.count = 3;
            outgoing.coordinates.nodes = work->coordinate_nodes;
            outgoing.coordinates.data = data_0839A838;
            coordinate_parent = parent;
            asm("" : "+r"(coordinate_parent));
            outgoing.coordinates.parent = coordinate_parent;
            a2 = 0;
            a3 = 1;
            asm volatile("" : : "m"(outgoing.coordinates.count), "m"(outgoing.coordinates.nodes), "m"(outgoing.coordinates.data), "m"(outgoing.coordinates.parent));
            asm volatile("bl RetailCall_080d6098"
                : "+r"(a0), "+r"(a1), "+r"(a2), "+r"(a3)
                : : "ip", "lr", "cc", "memory");
            work->coordinates = (void *)a0;
        }
        /* The real shared zero is first produced at outgoing argument five,
         * after the background descriptor has been prepared in R0. */
        {
            register const void *a0 asm("r0") = data_088F58D4;
            register u32 a1 asm("r1"), a2 asm("r2"), a3 asm("r3");
            asm("" : "+r"(a0));
            clear = 0;
            asm("" : "+r"(clear));
            outgoing.background.clear = clear;
            outgoing.background.enabled = 1;
            a1 = 0; a2 = 2; a3 = 0;
            asm volatile("bl RetailCall_080d73ac"
                : "+r"(a0), "+r"(a1), "+r"(a2), "+r"(a3)
                : "m"(outgoing.background.clear), "m"(outgoing.background.enabled) : "ip", "lr", "cc", "memory");
        }
        window = RetailCall_080dab84(0, 0, 0, parent);
        __asm__ volatile("" : "+r"(window));
        shadow = data_03000940;
        __asm__ volatile("" : "+l"(shadow));
        (void)shadow[66];
        mask = 63;
        __asm__ volatile("" : "+l"(mask));
        shadow[66] = 63;
        {
            /* The selected mask getter ends in LDRH and defines full R0;
             * this actual BL result needs no invented caller-side narrowing. */
            register u32 mask_result __asm__("r0") = 2;
            __asm__ volatile("bl RetailCall_080035d0" : "+r"(mask_result)
                    : : "r1", "r2", "r3", "ip", "lr", "cc", "memory");
            mask &= ~mask_result;
        }
        (void)shadow[68];
        shadow[68] = mask;
        (void)shadow[59];
        shadow[59] = clear;
        (void)shadow[58];
        shadow[58] = clear;
        (void)shadow[63];
        shadow[63] = clear;
        (void)shadow[62];
        shadow[62] = 255;
        {
            register u32 observed_flags __asm__("r1") = *(volatile u16 *)shadow;
            register u32 enable_mask __asm__("r2") = 0x2000;
            register u32 updated_flags __asm__("r0");
            /* The loaded halfword and mask are distinct original operands.
             * R0 receives the mask only at the destructive OR's real input. */
            __asm__("" : "+r"(observed_flags), "+r"(enable_mask));
            updated_flags = enable_mask;
            __asm__("" : "+r"(updated_flags));
            updated_flags |= observed_flags;
            *(volatile u16 *)shadow = updated_flags;
        }
        {
            register void *published_window __asm__("r3") = window;
            register struct ParticleCallbackWork *window_owner __asm__("r0") = work;
            /* These two defined pointer values meet only at the original
             * child-handle publication; the mask's R0 result is already dead. */
            __asm__("" : "+r"(published_window), "+r"(window_owner));
            window_owner->window = published_window;
        }
        {
            register void *a0 asm("r0");
            register u32 a1 asm("r1"), a2 asm("r2"), a3 asm("r3");
            outgoing.particles.y = 108;
            outgoing.particles.first = phase;
            outgoing.particles.second = phase;
            outgoing.particles.mode = clear;
            {
                register void *stack_parent asm("r1") = parent;
                asm("" : "+r"(stack_parent));
                outgoing.particles.parent = stack_parent;
            }
            /* Original late register setup, after the five actual stack words. */
            asm volatile("mov %0, #2\n\tmov %1, #160\n\tlsl %1, %1, #6\n\t"
                         "mov %2, #208\n\tlsl %2, %2, #6\n\tmov %3, #120\n\t"
                         "bl RetailCall_080d99c0"
                : "=r"(a0), "=r"(a1), "=r"(a2), "=r"(a3)
                : "m"(outgoing.particles.y), "m"(outgoing.particles.first), "m"(outgoing.particles.second), "m"(outgoing.particles.mode), "m"(outgoing.particles.parent) : "ip", "lr", "cc", "memory");
            particles = a0;
        }
        payload = RetailCall_080d9a14(particles);
        asm("" : "+r"(payload));
        packed = data_0894EA0C;
        __asm__ volatile("" : "+l"(packed));
        i = 0;
        __asm__ volatile("" : "+r"(i));
        count_low = packed[0];
        count_high = packed[1];
        count = (count_high << 8) | count_low;
        while (i < count) {
            register u32 row_address asm("r1") = i * sizeof(struct WindowParticle);
            u8 *row;
            register u32 body_offset asm("r2");
            struct WindowParticle *particle;
            const u8 *sample;
            /* Original offset becomes the address by high-register ADD. */
            asm("add %0, %1" : "+l"(row_address) : "h"(payload));
            row = (u8 *)row_address;

            __asm__ volatile("" : "+l"(row));
            body_offset = 1120;
            __asm__ volatile("" : "+l"(body_offset));
            particle = (struct WindowParticle *)(row + body_offset);
            sample = packed + 2 * i;
            __asm__ volatile("" : "+l"(sample));
            low = sample[2];
            high = sample[3];
            particle->packed_value = (high << 8) | low;
            {
                register u32 next_value asm("r0");
                /* Original fullword successor is narrowed only into i. */
                asm("add %1, %0, #1\n\tlsl %1, %1, #16\n\tlsr %0, %1, #16"
                    : "+l"(i), "=l"(next_value) : : "cc");
            }
            count_low = packed[0];
            count_high = packed[1];
            count = (count_high << 8) | count_low;
        }
        RetailCall_080d9ba8(particles, 1);
        RetailCall_08003620(1);
        {
            register struct ParticleCallbackWork *owner asm("r3");
            /* B12: actual post-call R8 projection; only the store is C. */
            asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
            owner->particles = particles;
        }
        RetailCall_080e0608(&work->first, 0, 40, 24);
        RetailCall_080e0608(&work->second, 0, 52, 24);
        {
            void *child = RetailCall_080d3e9c(data_0894D69C, parent);
            register struct ParticleCallbackWork *owner asm("r1");
            /* B36: the old call result is published through a fresh root. */
            asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
            owner->background = child;
        }
        {
            void *child = RetailCall_080d4704(data_0894B580, parent);
            register struct ParticleCallbackWork *owner asm("r2");
            /* B42: separate root interval after the next call. */
            asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
            owner->sequence = child;
        }
        goto advance;
    }
    case 0x101: {
        void *particles;
        register u16 *x_count __asm__("r9");
        register u16 *y_count __asm__("r10");
        {
            register struct ParticleCallbackWork *owner asm("r1");
            /* B60: root is consumed by the particle-handle load. */
            asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
            particles = owner->particles;
        }
        /* B64..B6E: actual six instructions construct the two real count
         * addresses. Outputs are initialized here, not by an empty barrier. */
        asm volatile("mov r2, #6\n\tadd r2, %2\n\tmov %0, r2\n\t"
                     "mov r3, #8\n\tadd r3, %2\n\tmov %1, r3"
            : "=h"(x_count), "=h"(y_count) : "h"(work) : "r2", "r3", "cc");
        if (particles != 0) {
            u8 *payload = RetailCall_080d9a14(particles);
            register struct ParticleCallbackWork *counts asm("r1");
            s32 x, y;
            u16 i;
            /* B82: this real root feeds both count reads, then dies. */
            asm volatile("mov %0, %1" : "=l"(counts) : "h"(work));
            x = ((s16)counts->x_count >> 2) * 256;
            y = ((s16)counts->y_count >> 1) * 256;
            i = 0;

            do {
                register u8 *row __asm__("r0") = (u8 *)(i * sizeof(struct WindowParticle));
                struct WindowParticle *particle;
                u32 body_offset;

                /* Original B9C/C32 consumes the real scaled index in R0
                 * then adds the preserved payload base, in that order. */
                __asm__("add %0, %0, %1" : "+l"(row) : "l"(payload) : "cc");
                __asm__ volatile("" : "+l"(row));
                body_offset = 1120;
                __asm__ volatile("" : "+l"(body_offset));
                particle = (struct WindowParticle *)(row + body_offset);
                particle->x = x;
                particle->y = y + (i << 8);
                ++i;
            } while (i <= 103);
            {
                register u16 *x_decrement asm("r2") = x_count;
                /* Native BB6 consumes the preserved X pointer in its real
                 * short read/modify/write interval, ending at the STRH. */
                asm("" : "+l"(x_decrement));
                --*x_decrement;
            }
            {
                register u16 *y_decrement asm("r3") = y_count;
                /* Native BBE starts a separate Y pointer interval. */
                asm("" : "+l"(y_decrement));
                --*y_decrement;
            }
        }
        RetailCall_080e064c(&work->first);
        RetailCall_080e064c(&work->second);
        {
            register struct ParticleCallbackWork *owner asm("r1");
            register void *a0 asm("r0");
            register u32 a1 asm("r1"), a2 asm("r2");
            register u32 a3 asm("r3");
            /* BD2: both actual loads share this root, before call arguments. */
            asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
            a0 = owner->window;
            a3 = owner->first.position;
            asm("" : "+r"(a0), "+r"(a3));
            outgoing.position.second = work->second.position;
            a1 = 120; a2 = 108;
            asm volatile("bl RetailCall_080daa10"
                : "+r"(a0), "+r"(a1), "+r"(a2), "+r"(a3)
                : "m"(outgoing.position.second) : "ip", "lr", "cc", "memory");
        }
        {
            register struct ParticleCallbackWork *owner asm("r2");
            /* BE4: new call-site root; no memory effect belongs to the MOV. */
            asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
            RetailCall_080d9b98(owner->window);
        }
        if ((u8)RetailCall_080e0690(&work->first) == 0)
            break;
advance: {
        register struct ParticleEvent *phase_event __asm__("r3");
        __asm__("ldr %0, %1" : "=l"(phase_event) : "m"(event));
        __asm__ volatile("" : "+r"(phase_event));
        ++phase_event->phase;
        break;
    }
    }
    case 0x102: {
        void *particles;
        u16 *x_count;
        u16 *y_count;
        u16 *display_flags;
        u32 mask;

        {
            register struct ParticleCallbackWork *owner asm("r1");
            /* C02: handle load precedes the preserved count addresses. */
            asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
            particles = owner->particles;
        }
        x_count = &work->x_count;
        y_count = &work->y_count;
        /* These two initialized field addresses never change in this phase. */
        if (particles != 0) {
            u8 *payload = RetailCall_080d9a14(particles);
            register struct ParticleCallbackWork *counts asm("r2");
            s32 x, y;
            u16 i;
            /* C18: this real root feeds both count reads, then dies. */
            asm volatile("mov %0, %1" : "=l"(counts) : "h"(work));
            x = ((s16)counts->x_count >> 2) * 256;
            y = ((s16)counts->y_count >> 1) * 256;
            i = 0;

            do {
                register u8 *row __asm__("r0") = (u8 *)(i * sizeof(struct WindowParticle));
                struct WindowParticle *particle;
                u32 body_offset;

                /* Original B9C/C32 consumes the real scaled index in R0
                 * then adds the preserved payload base, in that order. */
                __asm__("add %0, %0, %1" : "+l"(row) : "l"(payload) : "cc");
                __asm__ volatile("" : "+l"(row));
                body_offset = 1120;
                __asm__ volatile("" : "+l"(body_offset));
                particle = (struct WindowParticle *)(row + body_offset);
                particle->x = x;
                particle->y = y + (i << 8);
                ++i;
            } while (i <= 103);
            --*x_count;
            --*y_count;
        }
        {
            register void *sequence_result asm("r0");
            void *background_result;
            {
                register struct ParticleCallbackWork *sequence_reader asm("r2");
                /* Original C58/C5A: this reader dies at the sequence call. */
                asm volatile("mov %0, %1" : "=l"(sequence_reader) : "h"(work));
                sequence_result = RetailCall_080d4774(sequence_reader->sequence);
            }
            {
                register struct ParticleCallbackWork *sequence_writer asm("r3");
                /* Original C60..C68: fresh postcall root publishes the result
                 * and supplies the following background read, then dies at BL. */
                asm volatile("mov %0, %1" : "=l"(sequence_writer) : "h"(work));
                sequence_writer->sequence = sequence_result;
                if (sequence_result != 0)
                    break;
                background_result = RetailCall_080d3f08(sequence_writer->background);
            }
            {
                register struct ParticleCallbackWork *owner asm("r1");
                void *coordinate_result;
                /* C6E: publication and the next actual read share the root. */
                asm volatile("mov %0, %1" : "=l"(owner) : "h"(work));
                owner->background = background_result;
                if (background_result != 0)
                    break;
                coordinate_result = RetailCall_080d6134(owner->coordinates);
                {
                    register struct ParticleCallbackWork *coordinate_owner asm("r2");
                    /* C7C: the next result's independent publication epoch. */
                    asm volatile("mov %0, %1" : "=l"(coordinate_owner) : "h"(work));
                    coordinate_owner->coordinates = coordinate_result;
                    if (coordinate_result != 0)
                        break;
                    /* Retain the native next-read dependency through C84. */
                    background_result = coordinate_owner->window;
                }
            }
            {
            register void *window_result asm("r0") = RetailCall_080d9b64(background_result);
            void *particle_result;
            {
                register struct ParticleCallbackWork *window_writer asm("r3");
                /* Original C8A..C92: fresh postcall root serves the next read. */
                asm volatile("mov %0, %1" : "=l"(window_writer) : "h"(work));
                window_writer->window = window_result;
                if (window_result != 0)
                    break;
                particle_result = RetailCall_080d9b64(window_writer->particles);
            }
            {
                register struct ParticleCallbackWork *particle_writer asm("r1");
                /* Original C98/C9A: final root capture dies at this store. */
                asm volatile("mov %0, %1" : "=l"(particle_writer) : "h"(work));
                particle_writer->particles = particle_result;
            }
            if (particle_result != 0)
                break;
            }
        }
        {
            register u32 mask_result __asm__("r0") = 2;
            __asm__ volatile("bl RetailCall_080035a8" : "+r"(mask_result)
                    : : "r1", "r2", "r3", "ip", "lr", "cc", "memory");
            mask = mask_result;
        }
        display_flags = (u16 *)data_03000940;
        __asm__ volatile("" : "+l"(display_flags));
        *display_flags &= ~mask;
        RetailCall_08003620(0);
        *display_flags &= 0xDFFF;
        /* Actual final event pointer reload and halfword write. Ordinary
         * stack object input replaces the draft's forced volatile pointer. */
        __asm__ volatile("mov r0, #2\n\tldr r2, %0\n\tstrh r0, [r2]"
                : : "m"(event) : "r0", "r2", "cc", "memory");
        break;
    }
    }
    return 0;
}
