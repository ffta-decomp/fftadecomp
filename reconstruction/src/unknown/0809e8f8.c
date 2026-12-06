#define ADDRESS_03000940 0x03000940

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct BattleNode {
    u8 prefix[31];
    s8 direction;
    u8 unused32[16];
    u32 flags;
    u8 unused52[32];
    void *transition_resource;
};
struct SecondaryRecord { struct BattleNode *node; u16 phase; };
/* Full-byte fields retain the observed read-before-store shadow accesses. */
struct ShadowLane { u8 value:8; } __attribute__((packed));
struct TransitionShadow { u8 prefix[74]; struct ShadowLane lanes[4]; };
typedef char ShadowLaneSize[(sizeof(struct ShadowLane)==1)?1:-1];
#define gTransitionShadow (*(volatile struct TransitionShadow *)ADDRESS_03000940)
extern void (*const gTransitionCallback)(void *,u32,u32,u32,u32,u32);
extern void RefreshNodeBoundary(struct BattleNode *);
extern void PlayTransitionSound(u16);
extern void ApplyNodeOperation(struct BattleNode *,u16,s32,u16);

u32 CoreRegion30_0009E8F8(struct SecondaryRecord *record)
{
    register volatile struct ShadowLane *lane __asm__("r2");
    register u32 lane_value __asm__("r0");
    switch (record->phase) {
    case 0:
        gTransitionShadow.lanes[0].value=64;
        gTransitionShadow.lanes[1].value=63;
        gTransitionShadow.lanes[2].value=16;
        gTransitionShadow.lanes[3].value=0;
        gTransitionCallback(record->node->transition_resource,1,0,0,0,0);
        record->phase=1;
        break;
    case 1: {
        register volatile struct TransitionShadow *base __asm__("r0") = &gTransitionShadow;
        __asm__("" : "+r"(base));
        lane=&base->lanes[3];
        if (lane->value > 15)
            record->phase=2;
        else
            goto increment_lane;
        break;
    }
    case 2: {
        register volatile struct TransitionShadow *base __asm__("r0") = &gTransitionShadow;
        __asm__("" : "+r"(base));
        lane=&base->lanes[2];
        if (lane->value != 0) {
            lane_value=lane->value-1;
            goto store_lane;
        } else {
            {
                register struct BattleNode *flags_node __asm__("r0") = record->node;
                register u32 flags __asm__("r1");
                register u32 mask __asm__("r2");

                __asm__("" : "+l"(flags_node));
                flags=flags_node->flags;
                __asm__("" : "+l"(flags));
                mask=0xfffff7dfU;
                __asm__("" : "+l"(mask));
                flags&=mask;
                __asm__("" : "+l"(flags));
                mask=8;
                __asm__("" : "+l"(mask));
                flags|=mask;
                flags_node->flags=flags;
                RefreshNodeBoundary(flags_node);
            }
            PlayTransitionSound(144);
            {
                register struct BattleNode *operation_node __asm__("r0") = record->node;

                __asm__("" : "+l"(operation_node));
                ApplyNodeOperation(operation_node,0,operation_node->direction,0);
            }
            record->phase=3;
        }
        break;
    }
    case 3: {
        register volatile struct TransitionShadow *base __asm__("r0") = &gTransitionShadow;
        __asm__("" : "+r"(base));
        lane=&base->lanes[2];
        if (lane->value > 15)
            goto advance_phase_three;
increment_lane:
        lane_value=lane->value+1;
store_lane:
        __asm__("" : "+l"(lane), "+l"(lane_value));
        lane->value=lane_value;
        break;
advance_phase_three:
        record->phase=4;
        break;
    }
    case 4: {
        register volatile struct TransitionShadow *base __asm__("r1") = &gTransitionShadow;
        __asm__("" : "+r"(base));
        {
            register volatile struct ShadowLane *end_lane __asm__("r4") = &base->lanes[3];

            __asm__("" : "+l"(end_lane));
            if (end_lane->value != 0) {
                end_lane->value=end_lane->value-1;
            } else {
                register volatile struct ShadowLane *reset_cursor __asm__("r3") = &base->lanes[0];

                __asm__("" : "+l"(reset_cursor));
                reset_cursor->value=0;
                ++reset_cursor;
                __asm__("" : "+l"(reset_cursor));
                reset_cursor->value=0;
                base->lanes[2].value=16;
                end_lane->value=0;
                gTransitionCallback(record->node->transition_resource,0,0,0,0,0);
                record->phase=5;
            }
        }
        break;
    }
    case 5:
        return 0;
    }
    return 1;
}
