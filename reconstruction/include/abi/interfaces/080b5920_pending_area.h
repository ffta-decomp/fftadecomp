#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
typedef struct Actor {
    void *unit;
    u8 before_x[4];
    u16 x;
    u8 before_y[2];
    u16 y;
    u8 before_direction[17];
    u8 direction;
    u8 before_workspace[96];
    void *workspace;
} Actor;
typedef struct TargetRequest {
    void *unit;
    u8 source_x,source_y,target_x,target_y;
    u16 slot,action;
} TargetRequest;
typedef struct CandidatePoint {s8 x,y;u8 unknown[2];} CandidatePoint;
void *AllocateScratch(u32) __asm__("AllocateScratch");
void FreeScratch(void*) __asm__("FreeScratch");
u32 DirectionFromDelta(s32,s32) __asm__("DirectionFromDelta");
s32 CollectTargetPoints(TargetRequest*,s32,u32,CandidatePoint*) __asm__("CollectTargetPoints");
Actor *FindTargetAt(void*,s32,s32) __asm__("FindTargetAt");
u32 HasPendingEffect(void*,void*,u32,u32) __asm__("HasPendingEffect");
typedef char RequestSize[(sizeof(TargetRequest)==12)?1:-1];
typedef char WorkspaceOffset[((u32)&((Actor*)0)->workspace==128)?1:-1];
