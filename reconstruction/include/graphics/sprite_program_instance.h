#ifndef FFTA_SPRITE_PROGRAM_INSTANCE_H
#define FFTA_SPRITE_PROGRAM_INSTANCE_H
#include "ffta/types.h"
struct SpriteProgramNodeView;
struct SpriteProgramGroupView;
struct SpriteProgramNodeView *StartSpriteProgramInstance(struct SpriteProgramGroupView *group,
                                     struct SpriteProgramNodeView *state,
                                     u32 alternate, s32 tile_span,
                                     u32 bank, u32 selector, u32 index) __asm__("SceneTaskDependency_00021618");
#endif
