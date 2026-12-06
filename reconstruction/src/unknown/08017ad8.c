typedef unsigned char u8;
typedef unsigned short u16;
typedef struct SelectionFieldRequest {
    u8 unknown[21];
    u8 byte21;
    u16 unknown22, unknown24;
    u16 half26;
} SelectionFieldRequest;
extern void ApplySelectionByte_08017618(SelectionFieldRequest *request, u8 value);
extern void ApplySelectionHalfword_08017734(SelectionFieldRequest *request, u16 value);

void ApplySelectionRequestFields(SelectionFieldRequest *request) __asm__("SceneTaskDependency_00017AD8");
void ApplySelectionRequestFields(SelectionFieldRequest *request)
{
    ApplySelectionByte_08017618(request, request->byte21);
    ApplySelectionHalfword_08017734(request, (u16)(request->half26 * 2));
}
