typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;

/* Names match the original accesses and the checked MP2K TrkVolPitSet layout.
 * Only the accessed prefix is represented; this does not assert the complete
 * track allocation size. Signedness follows this entry's LDRSB/LDRB sites. */
enum { TRACK_UPDATE_VOLUME = 1, TRACK_UPDATE_PITCH = 4,
       TRACK_MODULATE_PITCH = 0, TRACK_MODULATE_VOLUME = 1,
       TRACK_MODULATE_PAN = 2, TRACK_RETAIN_OTHER_FLAGS = 250 };

struct AudioTrackMixPitchView {
    u8 flags;
    u8 unknown01[7];
    u8 midi_key;
    u8 fractional_pitch;
    s8 key_shift;
    s8 key_shift_adjust;
    s8 tuning;
    u8 pitch_adjust;
    s8 pitch_bend;
    u8 pitch_bend_range;
    u8 right_volume;
    u8 left_volume;
    u8 volume;
    u8 volume_scale;
    s8 pan;
    s8 pan_adjust;
    s8 modulation;
    u8 unknown23;
    u8 modulation_target;
};
typedef char ModulationTargetAt24[((u32)&((struct AudioTrackMixPitchView *)0)->modulation_target==24)?1:-1];

void UpdateAudioTrackVolumeAndPitch(void *unused_player, struct AudioTrackMixPitchView *track)
    __asm__("CoreLibrary42_00145A98");

void UpdateAudioTrackVolumeAndPitch(void *unused_player, struct AudioTrackMixPitchView *track)
{
    register u32 update_mask asm("r0") = TRACK_UPDATE_VOLUME;
    /* Original mask definition precedes the byte observation. Its sole
     * consumer is this raw bit test; the operand emits no instruction. */
    asm("" : "+r"(update_mask));
    update_mask &= track->flags;
    asm("" : "+r"(update_mask));
    if (update_mask) {
        u32 gain;
        u32 selector;
        s32 pan;
        register u32 sampled_gain asm("r3") = track->volume_scale;
        register u32 sampled_factor asm("r1");
        /* Original samples this byte into R3 before the destructive product. */
        asm("" : "+r"(sampled_gain));
        sampled_factor = track->volume;
        asm("" : "+r"(sampled_factor) : "r"(sampled_gain));
        gain = (sampled_gain * sampled_factor) >> 5;
        selector = track->modulation_target;
        if (selector == TRACK_MODULATE_VOLUME)
            gain = ((track->modulation + 128) * gain) >> 7;
        pan = track->pan * 2 + track->pan_adjust;
        if (selector == TRACK_MODULATE_PAN)
            pan += track->modulation;
        if (pan < -128)
            pan = -128;
        else if (pan > 127)
            pan = 127;
        track->right_volume = ((pan + 128) * gain) >> 8;
        track->left_volume = ((127 - pan) * gain) >> 8;
    }
    if (track->flags & TRACK_UPDATE_PITCH) {
        s32 product;
        register s32 pitch asm("r1");
        register s32 multiplicand asm("r0") = track->pitch_bend;
        /* Products are bounded by byte inputs. Multiplication expresses the
         * original shifts without C's undefined negative signed left shift. */
        asm("" : "+r"(multiplicand));
        product = multiplicand * track->pitch_bend_range;
        pitch = track->tuning;
        pitch += product;
        pitch *= 4;
        pitch += track->key_shift * 256;
        pitch += track->key_shift_adjust * 256;
        /* Preserve the real accumulated word until the next byte is read. */
        asm("" : "+r"(pitch));
        pitch = track->pitch_adjust + pitch;
        if (track->modulation_target == TRACK_MODULATE_PITCH)
            pitch += track->modulation * 16;
        track->midi_key = pitch >> 8;
        track->fractional_pitch = pitch;
    }
    track->flags &= TRACK_RETAIN_OTHER_FLAGS;
}
