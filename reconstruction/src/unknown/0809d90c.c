#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned char u8;
typedef unsigned int u32;
struct BattleSceneWorkBuffer { void *context; u8 remaining_state[2344]; };
typedef char BufferSize[sizeof(struct BattleSceneWorkBuffer)==2348?1:-1];
typedef void (*ClearBytesFunction)(void *, u32);
extern void *AllocateGlobalPoolBytes(u32);
struct BattleSceneWorkBuffer *CreateBattleSceneWorkBuffer(void *context)
{
    struct BattleSceneWorkBuffer *state;
    u32 byte_count = sizeof(struct BattleSceneWorkBuffer);
    state = AllocateGlobalPoolBytes(byte_count);
    (*(ClearBytesFunction *)ADDRESS_0836D4B8)(state, byte_count);
    state->context = context;
    return state;
}
