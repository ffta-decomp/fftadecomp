#include "abi/upstream/shubshub/control_flags.h"
typedef struct { s16 x, y, width, height; } Bounds;
typedef struct {
 u8 active, unknown_01;
 s16 x, y;
 u8 unknown_06[10];
 const void *graphic;
 u8 unknown_14[12];
 u8 updated, render_arg, unknown_22[2];
} Particle;
typedef struct {
 u32 tick;
 s16 x, first;
 u16 second, third, duration;
 u8 flag, value;
} ScriptEntry;
typedef struct {
 s8 background;
 u8 unknown_01;
 u16 frequency;
 u8 count, unknown_05;
 u16 offset_x, offset_y;
 u8 enabled, priority, spawn_mode, motion_mode, render_kind, unknown_0f;
 Bounds bounds;
 Particle particles[125];
 ScriptEntry *entries;
 u16 cursor, unknown_11b2;
 u32 tick;
 u8 scripted;
} Engine;
typedef char ParticleSize36[(sizeof(Particle) == 36) ? 1 : -1];
typedef char EntrySize16[(sizeof(ScriptEntry) == 16) ? 1 : -1];
typedef char EngineTailAt11AC[((u32)&((Engine *)0)->entries == 0x11ac) ? 1 : -1];
extern double RetailCall_0814383c(s32 value);
extern double RetailCall_081430f0(double value, double scale);
extern s32 RetailCall_081438bc(double value);
extern u32 RetailCall_08002804(void);
extern s32 RetailCall_08142950(s32 value, s32 divisor);
extern void RetailCall_0813ef4c(Particle *, Bounds *, s16, u16, u16, u8, u8);
extern void RetailCall_0813efdc(Particle *, Bounds *, s16, s16, u16, u16, u8, u16, u8, u8);
extern void RetailCall_0813e8fc(Particle *, const Bounds *);
extern void RetailCall_0813e7a4(Particle *, const Bounds *, s16, s16);
#define DECLARE_DRAW(name) extern void name(const void *,s32,s32,u8,u8,u8,u8,u8,u32,u8,u32)
DECLARE_DRAW(RetailCall_08001cf0);
DECLARE_DRAW(RetailCall_08001e18);
DECLARE_DRAW(RetailCall_08001f34);
DECLARE_DRAW(RetailCall_08002050);
#define SHADOW g_control_flags_03000940
#define ENTRY (engine->entries[engine->cursor])
#define DRAW(name) name(engine->particles[index].graphic, engine->particles[index].x, engine->particles[index].y, 0, 0, 0, 0, 0, 0, engine->priority, engine->particles[index].render_arg)
void CoreRegistered40_0013E348(Engine *engine, u16 x, u16 y, u16 third)
{
 s16 scroll_x = 0, scroll_y = 0;
 u16 x13 = 0, x15 = 0;
 s16 y13 = 0, y15 = 0;
 u8 index;
 if (!engine->enabled)
  return;
 if (engine->spawn_mode == 4) {
  x13 = (s32)((s16)x * 1.3);
  x15 = (s32)((s16)x * 1.5);
  y13 = (s32)(y * 1.3);
  y15 = (s32)(y * 1.5);
 }
 switch (engine->background) {
 case -1:
  scroll_x = 0;
  break;
 case 0:
  scroll_x = SHADOW.bg0hofs + engine->offset_x;
  scroll_y = SHADOW.bg0vofs + engine->offset_y;
  engine->offset_x = -SHADOW.bg0hofs;
  engine->offset_y = -SHADOW.bg0vofs;
  break;
 case 1:
  scroll_x = SHADOW.bg1hofs + engine->offset_x;
  scroll_y = SHADOW.bg1vofs + engine->offset_y;
  engine->offset_x = -SHADOW.bg1hofs;
  engine->offset_y = -SHADOW.bg1vofs;
  break;
 }
 for (index = 0; index < engine->count; ++index) {
  if (!engine->particles[index].active) {
   if (engine->scripted) {
    u16 cursor = engine->cursor;
    ScriptEntry *entries = engine->entries;
    u32 byte_offset = (u32)cursor * sizeof(ScriptEntry);
    ScriptEntry *entry = (ScriptEntry *)(byte_offset + (u32)entries);
    if (entry->tick && entry->tick == engine->tick) {
     RetailCall_0813efdc(&engine->particles[index], &engine->bounds,
      entry->x, entry->first, entry->second, entries[engine->cursor].third, entries[engine->cursor].flag,
      entries[engine->cursor].duration, engine->spawn_mode, entries[engine->cursor].value);
     ++engine->cursor;
    }
   } else if (RetailCall_08142950((s16)RetailCall_08002804(), engine->frequency) == 0) {
    if (engine->spawn_mode == 4) {
     u8 percent = RetailCall_08142950((s16)RetailCall_08002804(), 100);
     if (percent <= 69)
      RetailCall_0813ef4c(&engine->particles[index], &engine->bounds, (s16)x, y, third, 1, engine->motion_mode);
     else if (percent <= 89)
      RetailCall_0813ef4c(&engine->particles[index], &engine->bounds, (s16)x13, y13, third, 2, engine->motion_mode);
     else
      RetailCall_0813ef4c(&engine->particles[index], &engine->bounds, (s16)x15, y15, third, 3, engine->motion_mode);
    } else
     RetailCall_0813ef4c(&engine->particles[index], &engine->bounds, (s16)x, y, third, engine->spawn_mode, engine->motion_mode);
   }
   if (!engine->particles[index].active)
    continue;
  }
  switch (engine->motion_mode) {
  case 0:
   RetailCall_0813e8fc(&engine->particles[index], &engine->bounds);
   break;
  case 1:
   RetailCall_0813e7a4(&engine->particles[index], &engine->bounds, -(s16)scroll_x, -(s16)scroll_y);
   break;
  }
  if (engine->particles[index].updated) {
   switch (engine->render_kind) {
   case 0: DRAW(RetailCall_08001cf0); break;
   case 1: DRAW(RetailCall_08001e18); break;
   case 2: DRAW(RetailCall_08001f34); break;
   case 3: DRAW(RetailCall_08002050); break;
   }
  }
 }
 if (engine->scripted)
  ++engine->tick;
}
