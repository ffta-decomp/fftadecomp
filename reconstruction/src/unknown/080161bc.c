#include "ffta/unsigned_types.h"
extern u32 ReadChoiceTextMetric(const u8 *text);
extern u32 RoundUpChoiceMetric(u16 value,u16 multiple);

u32 GetChoiceTextTileWidth(const u8 *text)
{
 u32 metric=ReadChoiceTextMetric(text);
 metric=RoundUpChoiceMetric((u16)metric,8);
 return ((u16)metric)>>3;
}
