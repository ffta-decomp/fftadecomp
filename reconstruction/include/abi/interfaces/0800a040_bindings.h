typedef unsigned char u8;
typedef unsigned int u32;

extern u8 gRamBase[];
extern u32 EvaluateMissionEventByte(u32 value);
extern void ForwardMissionRecord(const void *descriptor, u8 condition);
