#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0809A800.c; original SHA256 2a684ae93c6b7f4a2077a570b0a193763ce459f7d050227245629870355cafea; original notices retained; no additional license grant. */

typedef struct ListNode ListNode;
typedef struct ListContext ListContext;
typedef struct EntityHolder EntityHolder;

typedef struct {
    u8 step;
    u8 flags;
    u8 unknown_02[2];
} StepState;

typedef struct {
    StepState *argument;
    u8 (*callback)(EntityHolder *value, StepState *argument);
} VisitorContext;

typedef struct {
    u8 unknown_00[24];
    ListContext *list;
} Owner;

extern void (*const g_callbacks_0836D4B8[])(void *destination, u32 size);
extern u8 func_08098BB0(EntityHolder *value, StepState *argument);
extern u32 func_0809ABE8(ListNode *node, void *payload);
extern void func_080C7CC0(ListContext *list,
                         u32 (*callback)(ListNode *, void *), void *payload);

/* Complete target [0x0809A800, 0x0809A848), 72 bytes. */
u8 func_0809A800(Owner *owner)
{
    VisitorContext visitor;
    StepState state;

    g_callbacks_0836D4B8[0](&state, sizeof(state));
    state.flags |= 1;
    {
        u8 (*callback)(EntityHolder *, StepState *) = func_08098BB0;

        visitor.argument = &state;
        visitor.callback = callback;
        func_080C7CC0(owner->list, func_0809ABE8, &visitor);
    }
    return state.step;
}
