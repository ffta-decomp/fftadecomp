typedef unsigned char u8;
typedef unsigned int u32;
struct EffectScanlineContext { u8 samples[324]; u8 channel; };
extern void StageDmaChannelTransfer(u32 channel, u32 source, u32 destination, u32 control);

void StageEffectScanlineTransfer(struct EffectScanlineContext *context)
{
    StageDmaChannelTransfer(context->channel, (u32)context,
                            0x04000052, 0x20400001);
}
