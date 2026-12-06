typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
extern const u8 SceneBackground[];
extern const u8 SceneOverlayA[];
extern const u8 SceneOverlayB[];
extern const u8 SceneOverlayC[];
extern const u8 SceneMarker[];
extern const u8 SceneMarkerPositions[];
extern void SpriteActive(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void SpriteBank(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void RenderEncodedSprites(u8 *,u32,u32);
void RenderFullSceneTextAndMarker(u8 *context) asm("CoreRegion_0012A440");
void RenderFullSceneTextAndMarker(u8 *context)
{
    SpriteActive(SceneBackground,80,128,0,0,0,0,0,0,0,0);
    RenderEncodedSprites(context,92,136);
    SpriteActive(*(void **)(context+664),240,154,0,0,1,0,0,576,0,0);
    SpriteActive(SceneOverlayA,192,16,0,0,0,0,0,0,0,0);
    SpriteActive(SceneOverlayB,192,32,0,0,0,0,0,0,0,0);
    SpriteBank(SceneOverlayC,192,48,0,0,0,0,0,0,0,0);
    SpriteActive(SceneMarker,SceneMarkerPositions[*(s8 *)(context+758)],8,0,0,0,0,0,0,0,0);
}
