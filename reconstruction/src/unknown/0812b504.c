typedef unsigned short u16;
typedef unsigned int u32;
extern const unsigned char SceneSpriteTemplate[];
extern u32 MeasureSceneEncodedPairs(void *);
extern void AppendSprite(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
void DrawSceneWidthPositionedSprite(void *context) asm("CoreRegion_0012B504");
void DrawSceneWidthPositionedSprite(void *context)
{
    u32 x = (u16)MeasureSceneEncodedPairs(context);
    AppendSprite(SceneSpriteTemplate,x+92,149,0,0,0,0,0,0,0,0);
}
