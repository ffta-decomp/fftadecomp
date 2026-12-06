typedef unsigned char u8;
typedef unsigned short u16;
struct SavedOptionsCloseFields {
    u8 unknown00[174];
    u8 field174;
    u8 unknown175;
    u16 field176;
};
struct SavedOptionsContext;
extern struct SavedOptionsCloseFields gSavedOptionsCloseFields;
extern struct SavedOptionsContext *gSavedOptionsContext;



void ClearSavedOptionsContext(void)
{
    struct SavedOptionsCloseFields *section = &gSavedOptionsCloseFields;
    section->field174 = 0;
    section->field176 = 0;
    gSavedOptionsContext = 0;
}
