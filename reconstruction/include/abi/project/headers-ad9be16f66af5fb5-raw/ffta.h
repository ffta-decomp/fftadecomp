typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef union __attribute__((packed,aligned(2))) {
    u16 raw;
    struct __attribute__((packed)) { u16 lower:6; u16 mode:4; u16 upper:6; } bits;
} PolicyWord;
typedef union __attribute__((packed)) {
    u8 raw;
    struct __attribute__((packed)) { u8 lower:6; u8 mode:2; } bits;
} PersistentFirst;
typedef union __attribute__((packed)) {
    u8 raw;
    struct __attribute__((packed)) { u8 mode:2; u8 upper:6; } bits;
} PersistentSecond;
typedef struct {
    PolicyWord flags;
    u8 unknown2;
    u8 current_location;
    u8 next_location;
    u8 target_location;
    u8 route_count;
    u8 route_index;
    u8 position_state;
    u8 route_bytes[43];
} TrackedLocation;
/* Actual eight-bit associated selector spans bit7 of byte2 and bits0..6
 * of byte3. Packed access preserves the original two byte observations. */
typedef union __attribute__((packed)) {
    struct __attribute__((packed)) { u16 lower:7; u16 index:8; u16 upper:1; } bits;
    u8 bytes[2];
} AssociationIndex;
typedef struct __attribute__((packed)) { PersistentFirst first; PersistentSecond second; AssociationIndex association; u8 suffix[2]; } PersistentLocation;
typedef char PolicyWordSize[(sizeof(PolicyWord)==2)?1:-1];
#define OFFSET(T,F) ((u32)&(((T *)0)->F))
typedef char RuntimeSize[(sizeof(TrackedLocation)==52)?1:-1];
typedef char PersistentSize[(sizeof(PersistentLocation)==6)?1:-1];
typedef char RouteOffset[(OFFSET(TrackedLocation,route_bytes)==9)?1:-1];
typedef char PositionOffset[(OFFSET(TrackedLocation,position_state)==8)?1:-1];
extern u8 *gLocationContext;
extern u8 gSaveData[];
extern u32 EnumerateLocationNeighbors(u32 location,u8 *output);
extern u32 FindLocationRoute(u32 start,u32 target,u8 *route);
extern u32 AreLocationsAdjacent(u32 first,u32 second);
extern u32 ResolveAssociatedLocation(u32 index);
extern u32 NextRandom15(void);
extern u32 UnsignedRemainder(u32 dividend,u32 divisor);

typedef char AssociationSize[sizeof(AssociationIndex)==2?1:-1];
typedef char AssociationOffset[OFFSET(PersistentLocation,association)==2?1:-1];
