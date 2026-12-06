#ifndef FFTA_JOB_DEFINITION_PROPERTIES_H
#define FFTA_JOB_DEFINITION_PROPERTIES_H

#define JOB_PROPERTY_NAME_ID 0
#define JOB_PROPERTY_RACE_ID 1
#define JOB_PROPERTY_EQUIPMENT_CLASS_INDEX 36
#define JOB_PROPERTY_ABILITY_FIRST_INDEX 37
#define JOB_PROPERTY_ABILITY_LAST_INDEX 38

/* Pass the fallback job through unchanged. The ability range is inclusive. */
#define ReadJobNameId(job, fallback) \
    GetJobProperty((job), (fallback), JOB_PROPERTY_NAME_ID)
#define ReadJobRaceId(job, fallback) \
    GetJobProperty((job), (fallback), JOB_PROPERTY_RACE_ID)
#define ReadJobEquipmentClassIndex(job, fallback) \
    GetJobProperty((job), (fallback), JOB_PROPERTY_EQUIPMENT_CLASS_INDEX)
#define ReadJobAbilityFirstIndex(job, fallback) \
    GetJobProperty((job), (fallback), JOB_PROPERTY_ABILITY_FIRST_INDEX)
#define ReadJobAbilityLastIndex(job, fallback) \
    GetJobProperty((job), (fallback), JOB_PROPERTY_ABILITY_LAST_INDEX)
#define ReadUnitJobEquipmentClassIndex(unit) \
    GetUnitProperty((unit), JOB_PROPERTY_EQUIPMENT_CLASS_INDEX)

#endif
