typedef unsigned char u8;
extern void UpdateSelectionWidget(void *widget);

void UpdateManagedSelectionWidgets(u8 *controller)
{
    UpdateSelectionWidget(controller + 76);
    UpdateSelectionWidget(controller + 96);
}
