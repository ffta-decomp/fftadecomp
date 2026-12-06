#ifndef FFTA_UNIT_FIELD_ACCESS_H
#define FFTA_UNIT_FIELD_ACCESS_H

/* Selector IDs for ReadUnitField. The backing bytes are at unit +0x09
 * for level and +0x0A for experience. */
#define UNIT_FIELD_LEVEL 6
#define UNIT_FIELD_EXPERIENCE 7

#define ReadUnitLevel(unit) ReadUnitField((unit), UNIT_FIELD_LEVEL)
#define ReadUnitExperience(unit) ReadUnitField((unit), UNIT_FIELD_EXPERIENCE)

#endif
