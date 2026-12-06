#ifndef BATTLE_NEARBY_SELECTION_INTERFACES_H
#define BATTLE_NEARBY_SELECTION_INTERFACES_H
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct SelectionNode {
    u8 *unit;
    u8 unknown04[24];
    u8 flags;
    u8 unknown1d[27];
    u16 mode, unknown3a;
    void *object;
};
struct NearbySelection {
    void *context;
    struct SelectionNode **candidates;
    struct SelectionNode *selected;
    s8 saved_mode, result_x, result_y;
    u8 found, index, count;
    u16 unknown12, selector, depth, continuation[1];
};
extern u32 CheckUnitNeighborhood(void *, s8, s8, u8);
extern void FindNearbyPosition(struct SelectionNode *, s8 *, s8 *, u8);
extern u32 ReadScaledEquipmentValue(u8 *);
extern void PrepareNodeObject(struct SelectionNode *);
extern void StartNodeObject(struct SelectionNode *);
extern void ApplySelectedNode(void *, u8, struct SelectionNode *);
extern u32 IsObjectReady(void *);
extern void ReleaseCandidateArray(void *);

typedef char CheckNodeSize[(sizeof(struct SelectionNode)==64)?1:-1];
typedef char CheckStateSize[(sizeof(struct NearbySelection)==28)?1:-1];
#endif
