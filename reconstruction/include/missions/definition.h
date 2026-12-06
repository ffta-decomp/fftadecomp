#ifndef FFTA_MISSION_DEFINITION_H
#define FFTA_MISSION_DEFINITION_H

#include "ffta/unsigned_types.h"

/* Established selectors for the linked mission-definition getter. */
#define MISSION_PROPERTY_BEHAVIOR_CODE 1
#define MISSION_PROPERTY_ICON_GROUP 2
#define MISSION_PROPERTY_GIL_REWARD 30

/* Selector results can be scalar values or addresses encoded as u32. */
extern u32 GetMissionProperty(u16 mission_id, u8 selector);

#endif
