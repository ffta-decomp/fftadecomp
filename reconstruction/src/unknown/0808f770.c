#include "symbol-map/unknown_ewram.h"
void PublishBattleWorkPool(void *pool)
{
    *(void **)data_0200F458 = pool;
}
