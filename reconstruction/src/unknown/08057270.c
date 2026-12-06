typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *SceneStateRoot;
extern void PlaySceneCue(u32 cue);


void SceneTaskDependency_00057270(u8 *state)
{
    PlaySceneCue(100u);
    state[0] = 220u;
    SceneStateRoot[0x2D38] = 120u;
}
